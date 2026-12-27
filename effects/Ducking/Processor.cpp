#include "Parameters.h"
#include "gui/ParameterPanel.h"
#include "gui/EffectPresets.h"
#include "parameters/EffectProcessor.h"

namespace vstifx::ducking {
namespace {

class CurveEditor final : public juce::Component, private juce::Timer {
public:
    CurveEditor(juce::AudioProcessorValueTreeState& parameters, juce::UndoManager& history,
                std::function<Nodes()> getNodes)
        : state(parameters), undo(history), read(std::move(getNodes))
    {
        setName("Ducking curve");
        setWantsKeyboardFocus(true);
        addAndMakeVisible(factory);
        factory.setTextWhenNothingSelected("Factory curves");
        factory.addItemList({"Deep Pump", "Tight Kick", "Gentle Pulse"}, 1);
        factory.onChange = [this] {
            if (const auto preset = factory.getSelectedId(); preset > 0) {
                undo.beginNewTransaction("Ducking curve");
                applyPreset(preset);
                factory.setSelectedId(0, juce::dontSendNotification);
            }
        };
        addAndMakeVisible(gestureHint);
        gestureHint.setText("Drag points or use PgUp/PgDn and arrows. Shift adjusts curvature.", juce::dontSendNotification);
        startTimerHz(16);
    }

    void resized() override
    {
        auto r = getLocalBounds().reduced(10, 7);
        auto header = r.removeFromTop(30);
        factory.setBounds(header.removeFromLeft(150));
        gestureHint.setBounds(header.withTrimmedLeft(8));
        graph = r.reduced(9);
    }

    void paint(juce::Graphics& g) override
    {
        g.setColour(palette.panel);
        g.fillRoundedRectangle(getLocalBounds().toFloat(), 6);
        g.setColour(palette.grid);
        for (int i = 0; i <= 8; ++i) {
            const auto pos = toPoint({i / 8.0, i / 8.0, 0});
            g.drawVerticalLine(static_cast<int>(pos.x), static_cast<float>(graph.getY()), static_cast<float>(graph.getBottom()));
            if (i % 2 == 0)
                g.drawHorizontalLine(static_cast<int>(pos.y), static_cast<float>(graph.getX()), static_cast<float>(graph.getRight()));
        }
        const auto source = read();
        const auto model = ordered(source);
        juce::Path line;
        for (int i = 0; i <= 240; ++i) {
            const auto time = i / 240.0;
            const auto p = toPoint({time, curveAt(model, time), 0});
            if (i == 0)
                line.startNewSubPath(p);
            else
                line.lineTo(p);
        }
        g.setColour(palette.accent);
        g.strokePath(line, juce::PathStrokeType(2));
        for (std::size_t i = 0; i < source.size(); ++i) {
            const auto p = toPoint(source[i]);
            g.fillEllipse(juce::Rectangle<float>(9, 9).withCentre(p));
            if (i == selected && hasKeyboardFocus(false))
                g.drawEllipse(juce::Rectangle<float>(15, 15).withCentre(p), 1.5f);
        }
    }

    void mouseDown(const juce::MouseEvent& event) override
    {
        if (active >= 0 || !graph.expanded(8).contains(event.getPosition()))
            return;
        auto best = 15.0f;
        const auto nodes = read();
        for (std::size_t i = 0; i < nodes.size(); ++i) {
            const auto distance = event.position.getDistanceFrom(toPoint(nodes[i]));
            if (distance < best) {
                best = distance;
                active = static_cast<int>(i);
            }
        }
        if (active < 0)
            return;
        selected = static_cast<std::size_t>(active);
        grabKeyboardFocus();
        curvature = event.mods.isShiftDown() && active != static_cast<int>(nodeCount - 1);
        originalCurvature = nodes[static_cast<std::size_t>(active)].curvature;
        undo.beginNewTransaction("Adjust curve point");
        forGesture([](auto& p) { p.beginChangeGesture(); });
    }

    void mouseDrag(const juce::MouseEvent& event) override
    {
        if (active < 0)
            return;
        const auto point = static_cast<std::size_t>(active);
        const auto x = (event.position.x - graph.getX()) / graph.getWidth();
        const auto y = (graph.getBottom() - event.position.y) / graph.getHeight();
        if (curvature) {
            update(point, shape, std::clamp(originalCurvature - event.getDistanceFromDragStartY() / 65.0, -1.0, 1.0));
        } else {
            if (point > 0 && point + 1 < nodeCount)
                update(point, time, std::clamp(x, 0.0f, 1.0f));
            update(point, gain, std::clamp(y, 0.0f, 1.0f));
        }
        repaint();
    }

    void mouseUp(const juce::MouseEvent&) override
    {
        if (active < 0)
            return;
        forGesture([](auto& p) { p.endChangeGesture(); });
        active = -1;
    }

    bool keyPressed(const juce::KeyPress& key) override
    {
        const auto code = key.getKeyCode();
        if (code == juce::KeyPress::pageUpKey || code == juce::KeyPress::pageDownKey) {
            if (code == juce::KeyPress::pageUpKey && selected > 0)
                --selected;
            if (code == juce::KeyPress::pageDownKey && selected + 1 < nodeCount)
                ++selected;
            repaint();
            return true;
        }

        const auto horizontal = code == juce::KeyPress::leftKey || code == juce::KeyPress::rightKey;
        const auto vertical = code == juce::KeyPress::upKey || code == juce::KeyPress::downKey;
        if ((!horizontal && !vertical) || active >= 0)
            return false;

        const auto dir = code == juce::KeyPress::rightKey || code == juce::KeyPress::upKey ? 1.0 : -1.0;
        const auto node = read()[selected];
        const auto attr = horizontal ? time : key.getModifiers().isShiftDown() ? shape : gain;
        if ((attr == time && selected == 0) || (attr != gain && selected + 1 == nodeCount))
            return true;

        const auto next = attr == time ? std::clamp(node.time + dir * 0.01, 0.0, 1.0)
            : attr == gain ? std::clamp(node.gain + dir * 0.02, 0.0, 1.0)
                           : std::clamp(node.curvature + dir * 0.05, -1.0, 1.0);
        undo.beginNewTransaction("Adjust curve point");
        update(selected, attr, next, true);
        repaint();
        return true;
    }

private:
    void timerCallback() override { repaint(); }

    [[nodiscard]] juce::Point<float> toPoint(const Node& node) const noexcept
    {
        return {static_cast<float>(graph.getX() + graph.getWidth() * node.time),
                static_cast<float>(graph.getBottom() - graph.getHeight() * node.gain)};
    }

    [[nodiscard]] juce::RangedAudioParameter& parameter(std::size_t point, Attribute attr) const
    {
        return *state.getParameter(juce::String(parameterSpecs()[curveIndex(point, attr)].id));
    }

    void forGesture(const auto& fn) const
    {
        const auto point = static_cast<std::size_t>(active);
        if (curvature) {
            fn(parameter(point, shape));
        } else {
            if (point > 0 && point + 1 < nodeCount)
                fn(parameter(point, time));
            fn(parameter(point, gain));
        }
    }

    void update(std::size_t point, Attribute attr, double value, bool preset = false)
    {
        auto& param = parameter(point, attr);
        if (preset)
            param.beginChangeGesture();
        param.setValueNotifyingHost(param.convertTo0to1(static_cast<float>(value)));
        if (preset)
            param.endChangeGesture();
    }

    void applyPreset(int preset)
    {
        for (std::size_t i = 0; i < nodeCount; ++i) {
            auto n = defaultCurve[i];
            if (preset == 2 && i > 0 && i < nodeCount - 1)
                n.time = std::pow(n.time, 1.5);
            if (preset == 3)
                n.gain = std::lerp(0.55, 1.0, n.gain);
            if (i > 0 && i + 1 < nodeCount)
                update(i, time, n.time, true);
            update(i, gain, n.gain, true);
            if (i + 1 < nodeCount)
                update(i, shape, n.curvature, true);
        }
    }

    juce::AudioProcessorValueTreeState& state;
    juce::UndoManager& undo;
    std::function<Nodes()> read;
    gui::Palette palette;
    juce::ComboBox factory;
    juce::Label gestureHint;
    juce::Rectangle<int> graph;
    int active{-1};
    std::size_t selected{};
    double originalCurvature{};
    bool curvature{};
};

class Processor final : public EffectProcessor {
public:
    Processor()
        : EffectProcessor(BusesProperties().withInput("Input", juce::AudioChannelSet::stereo(), true)
                                           .withOutput("Output", juce::AudioChannelSet::stereo(), true)
                                           .withInput("Trigger", juce::AudioChannelSet::stereo(), false),
                          "VSTi-FX Ducking", "VSTiFXDucking", parameterSpecs()) {}

    bool acceptsMidi() const override { return true; }
    bool isBusesLayoutSupported(const BusesLayout& layout) const override
    {
        if (!monoOrStereo(layout))
            return false;
        const auto aux = layout.inputBuses.getReference(1);
        return aux.isDisabled() || aux == juce::AudioChannelSet::mono() || aux == juce::AudioChannelSet::stereo();
    }

    juce::AudioProcessorEditor* createEditor() override
    {
        return new gui::ParameterPanel(*this, state, undo, parameterSpecs(), {
            "Attenuation", 36.0f, [this] { return reduction.exchange(0, std::memory_order_relaxed); }, {}},
            std::make_unique<CurveEditor>(state, undo, [this] { return readNodes(); }), curveStart,
            gui::effectPresets(*this, {{"EDM", "Quarter Note Pump", {}},
                {"EDM", "Eighth Note Pulse", {{"division", 2}, {"depth_pct", 60}}},
                {"Sound Design", "Free Swell", {{"mode", 1}, {"period_ms", 1800}, {"mix_pct", 72}}}}));
    }

    void prepareToPlay(double rate, int) override { sampleRate = rate; reset(); }
    void reset() override { engine.prepare(sampleRate, settings()); }
    void processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi) override { render(buffer, midi, false); }
    void processBlock(juce::AudioBuffer<double>& buffer, juce::MidiBuffer& midi) override { render(buffer, midi, false); }
    void processBlockBypassed(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi) override { render(buffer, midi, true); }
    void processBlockBypassed(juce::AudioBuffer<double>& buffer, juce::MidiBuffer& midi) override { render(buffer, midi, true); }

private:
    [[nodiscard]] Nodes readNodes() const noexcept
    {
        auto nodes = defaultCurve;
        for (std::size_t i = 0; i < nodes.size(); ++i) {
            if (i > 0 && i + 1 < nodes.size())
                nodes[i].time = value(curveIndex(i, time));
            nodes[i].gain = value(curveIndex(i, gain));
            nodes[i].curvature = value(curveIndex(i, shape));
        }
        return nodes;
    }

    [[nodiscard]] Settings settings() const noexcept
    {
        return {static_cast<Mode>(static_cast<int>(value(mode))), value(period) * 0.001, value(offset) / 360,
                value(depth) * 0.01, value(mix) * 0.01, value(attack), value(release), value(threshold), on(bypass)};
    }

    [[nodiscard]] Transport transport() const noexcept
    {
        Transport result;
        double beatsPerBar = 4;
        if (const auto* host = getPlayHead()) {
            if (const auto pos = host->getPosition()) {
                if (const auto tempo = pos->getBpm(); tempo && std::isfinite(*tempo) && *tempo > 0)
                    result.bpm = *tempo;
                if (const auto tick = pos->getPpqPosition(); tick && std::isfinite(*tick)) {
                    result.anchored = true;
                    result.ppq = *tick;
                }
                if (const auto meter = pos->getTimeSignature(); meter && meter->numerator > 0 && meter->denominator > 0)
                    beatsPerBar = 4.0 * meter->numerator / meter->denominator;
                result.playing = pos->getIsPlaying();
            }
        }
        result.beats = beatsFor(static_cast<int>(value(division)), static_cast<int>(value(modifier)), beatsPerBar);
        return result;
    }

    template <class T>
    void render(juce::AudioBuffer<T>& buffer, const juce::MidiBuffer& midi, bool hostBypass) noexcept
    {
        juce::ScopedNoDenormals noDenormals;
        auto controls = settings();
        controls.bypass |= hostBypass;
        engine.begin(controls, transport());
        const auto curve = ordered(readNodes());
        auto audio = getBusBuffer(buffer, false, 0);
        const auto side = getBusBuffer(buffer, true, 1);
        auto event = midi.cbegin();
        const auto end = midi.cend();
        float gr{};
        for (int i = 0; i < audio.getNumSamples(); ++i) {
            bool fire = false;
            while (event != end && (*event).samplePosition <= i) {
                const auto message = *event++;
                fire |= message.numBytes >= 3 && (message.data[0] & 0xf0) == 0x90 && message.data[2] != 0;
            }
            double trigger{};
            if (controls.mode == Mode::audio) {
                const auto& detector = side.getNumChannels() > 0 ? side : audio;
                for (int channel = 0; channel < detector.getNumChannels(); ++channel)
                    trigger = std::max(trigger, std::abs(dsp::finiteSample(static_cast<double>(detector.getSample(channel, i)))));
            }
            const auto factor = engine.gain(curve, fire, trigger);
            for (int channel = 0; channel < audio.getNumChannels(); ++channel)
                audio.setSample(channel, i, dsp::finiteSample(audio.getSample(channel, i)) * static_cast<T>(factor));
            gr = std::max(gr, static_cast<float>(1 - factor));
        }
        const auto db = -20.0f * std::log10(std::max(1e-6f, 1 - gr));
        auto old = reduction.load(std::memory_order_relaxed);
        if (db > old)
            reduction.compare_exchange_strong(old, db, std::memory_order_relaxed);
    }

    Engine engine;
    double sampleRate{48000};
    std::atomic<float> reduction{};
};

} // namespace
} // namespace vstifx::ducking

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new vstifx::ducking::Processor(); }
