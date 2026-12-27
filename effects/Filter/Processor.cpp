#include "Filter.h"
#include "Parameters.h"
#include "dsp/JuceStereo.h"
#include "gui/EffectPresets.h"
#include "gui/ParameterPanel.h"

namespace vstifx::filter {
namespace {

class ResponsePlot final : public juce::Component, private juce::Timer {
public:
    using Read = std::function<Settings()>;
    ResponsePlot(Read parameters, const std::atomic<float>& frequency, const std::atomic<float>& rate)
        : read(std::move(parameters)), liveFrequency(frequency), sampleRate(rate)
    {
        setTitle("Live filter response");
        startTimerHz(30);
    }

    void paint(juce::Graphics& g) override
    {
        const auto bounds = getLocalBounds().toFloat();
        g.setColour(colours.panel);
        g.fillRoundedRectangle(bounds, 6);
        const auto area = bounds.reduced(12).withTrimmedTop(24).withTrimmedBottom(15);
        const auto rate = static_cast<double>(sampleRate.load(std::memory_order_relaxed));
        const auto topFrequency = std::min(20000.0, rate * 0.465);
        const auto frequency = static_cast<double>(liveFrequency.load(std::memory_order_relaxed));
        const auto controls = read();
        const auto xAt = [&](double hz) { return area.getX() + area.getWidth()
            * static_cast<float>(std::log(hz / 20) / std::log(topFrequency / 20)); };
        const auto yAt = [&](double dB) { return area.getBottom()
            - area.getHeight() * static_cast<float>((std::clamp(dB, -72.0, 30.0) + 72) / 102); };
        g.setColour(colours.grid);
        for (auto hz : {50, 100, 200, 500, 1000, 2000, 5000, 10000})
            if (hz < topFrequency)
                g.drawVerticalLine(static_cast<int>(xAt(hz)), area.getY(), area.getBottom());
        for (auto db : {-60, -48, -36, -24, -12, 0, 12, 24})
            g.drawHorizontalLine(static_cast<int>(yAt(db)), area.getX(), area.getRight());
        juce::Path curve;
        for (int i = 0; i <= 420; ++i) {
            const auto hz = 20 * std::pow(topFrequency / 20, static_cast<double>(i) / 420);
            const auto point = juce::Point{ xAt(hz), yAt(20 * std::log10(std::max(1e-8, response(controls, rate, frequency, hz)))) };
            if (i == 0) curve.startNewSubPath(point);
            else curve.lineTo(point);
        }
        g.setColour(colours.accent);
        g.strokePath(curve, juce::PathStrokeType(1.7f));
        g.setColour(colours.text);
        g.drawText("Small-signal response", bounds.reduced(12).removeFromTop(20), juce::Justification::centredLeft);
        g.drawText(juce::String(frequency, 0) + " Hz", bounds.reduced(12).removeFromTop(20), juce::Justification::centredRight);
    }

private:
    void timerCallback() override { repaint(); }
    Read read;
    const std::atomic<float>& liveFrequency;
    const std::atomic<float>& sampleRate;
    gui::Palette colours;
};

class Processor final : public EffectProcessor {
public:
    Processor()
        : EffectProcessor(BusesProperties().withInput("Input", juce::AudioChannelSet::stereo(), true)
                                           .withOutput("Output", juce::AudioChannelSet::stereo(), true),
                          "VSTi-FX Filter", "VSTiFXFilter", parameterSpecs()) {}

    juce::AudioProcessorEditor* createEditor() override
    {
        return new gui::ParameterPanel(*this, state, undo, parameterSpecs(),
            {"Output", 1.0f, [this] { return peak.exchange(0, std::memory_order_relaxed); }, {}, true},
            std::make_unique<ResponsePlot>([this] { return settings(false); }, frequency, displayRate), 0,
            gui::effectPresets(*this, {{"Filters", "Clean Low-Pass", {}},
                {"Modulation", "Tempo Sweep", {{"sync", 1}, {"division", 6}, {"lfo_oct", 2.5}, {"q", 2.2}}},
                {"Modulation", "Warm Envelope", {{"model", 1}, {"cutoff_hz", 500}, {"env_oct", 3.2}, {"drive_db", 7}}}}));
    }

    void prepareToPlay(double rateValue, int) override { displayRate.store(static_cast<float>(rateValue)); engine.prepare(rateValue, settings(false)); }
    void reset() override { engine.reset(settings(false)); }
    void processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&) override { render(buffer, false); }
    void processBlock(juce::AudioBuffer<double>& buffer, juce::MidiBuffer&) override { render(buffer, false); }
    void processBlockBypassed(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&) override { render(buffer, true); }
    void processBlockBypassed(juce::AudioBuffer<double>& buffer, juce::MidiBuffer&) override { render(buffer, true); }

private:
    [[nodiscard]] Settings settings(bool hostBypass, bool readTempo = false) const noexcept
    {
        double lfoRate = value(rate);
        if (readTempo && on(sync)) {
            double bpm = 120;
            if (const auto* host = getPlayHead())
                if (const auto info = host->getPosition())
                    if (const auto tempo = info->getBpm(); tempo && std::isfinite(*tempo) && *tempo > 0)
                        bpm = *tempo;
            lfoRate = bpm / (60 * dsp::divisionInBeats[static_cast<std::size_t>(value(division))]);
        }
        return {static_cast<Mode>(static_cast<int>(value(mode))), static_cast<Model>(static_cast<int>(value(model))),
            static_cast<dsp::Wave>(static_cast<int>(value(wave))), static_cast<int>(value(slope)) + 1,
            value(cutoff), value(q), value(drive), lfoRate, value(lfoDepth), value(envDepth), value(attack), value(release),
            hostBypass || on(bypass) ? 0.0 : value(mix) * 0.01};
    }

    template <class T>
    void render(juce::AudioBuffer<T>& buffer, bool hostBypass) noexcept
    {
        engine.update(settings(hostBypass, true));
        const auto amplitude = dsp::renderStereo(buffer, getMainBusNumOutputChannels(), [this](auto frame) { return engine.process(frame); });
        frequency.store(static_cast<float>(engine.frequency()), std::memory_order_relaxed);
        dsp::offerPeak(peak, amplitude);
    }

    Engine engine;
    std::atomic<float> peak{}, frequency{1800}, displayRate{48000};
};

} // namespace
} // namespace vstifx::filter

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new vstifx::filter::Processor(); }
