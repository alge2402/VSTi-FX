#include "Processor.h"
#include "gui/Theme.h"
#include "gui/PresetBar.h"

#include <juce_dsp/juce_dsp.h>
#include <array>

namespace vstifx::eq {
namespace {

class Editor final : public juce::AudioProcessorEditor, private juce::Timer {
public:
    explicit Editor(Processor& processor)
        : AudioProcessorEditor(processor), effect(processor), tooltips(this),
          presetBar(processor, [this](const void* data, int bytes) { return effect.loadState(data, bytes); }, {
              {"Mixing", "Flat", [this] { effect.applyFactory(0); }},
              {"Mixing", "Mix Cleanup", [this] { effect.applyFactory(1); }},
              {"Stereo", "Side Air", [this] { effect.applyFactory(2); }}
          })
    {
        setLookAndFeel(&theme);
        heading.setText(processor.getName() + "  " JucePlugin_VersionString, juce::dontSendNotification);
        addAndMakeVisible(heading);
        heading.setFont(juce::FontOptions(23.0f).withStyle("Bold"));
        addAndMakeVisible(peak);
        peak.setJustificationType(juce::Justification::centredRight);
        for (auto* title : {&frequencyTitle, &gainTitle, &qTitle, &outputTitle}) {
            addAndMakeVisible(*title);
            title->setJustificationType(juce::Justification::centred);
        }
        for (auto* control : {&autoButton, &bypassButton, &bandEnable})
            addAndMakeVisible(*control);
        attachToggle(autoButton, autoGain, autos);
        attachToggle(bypassButton, bypass, bypassAttachment);
        configureSlider(output, outputDb, outputAttachment);
        addAndMakeVisible(selection);
        for (std::size_t i = 0; i < tabs.size(); ++i) {
            auto& tab = tabs[i];
            tab.setButtonText(i == 0 ? "Low Cut" : i == tabs.size() - 1 ? "High Cut" : juce::String(static_cast<int>(i)));
            tab.setClickingTogglesState(true);
            tab.setRadioGroupId(101);
            tab.onClick = [this, i] { select(i); };
            tab.setTooltip("Select a filter to edit");
            addAndMakeVisible(tab);
        }
        for (auto* control : {&kind, &channel, &slope})
            addAndMakeVisible(*control);
        addAndMakeVisible(presetBar);
        for (auto* button : {&undo, &redo})
            addAndMakeVisible(*button);
        undo.onClick = [this] { effect.undo.undo(); };
        redo.onClick = [this] { effect.undo.redo(); };
        select(1);
        setResizable(true, true);
        setResizeLimits(750, 505, 1450, 1000);
        setSize(870, 505);
        effect.showTrace.store(true, std::memory_order_relaxed);
        startTimerHz(24);
    }

    ~Editor() override
    {
        stopTimer();
        effect.showTrace.store(false, std::memory_order_relaxed);
        setLookAndFeel(nullptr);
    }

    void paint(juce::Graphics& g) override
    {
        const auto& c = theme.palette;
        g.fillAll(c.surface);
        g.setColour(c.panel);
        g.fillRoundedRectangle(plot.expanded(11, 12).toFloat(), 8);
        const auto left = static_cast<float>(plot.getX()), top = static_cast<float>(plot.getY());
        const auto width = static_cast<float>(plot.getWidth()), height = static_cast<float>(plot.getHeight());
        const auto xAt = [&](double hz) { return left + width * static_cast<float>(std::log(hz / 20) / std::log(1000)); };
        const auto responseY = [&](double db) { return top + height * static_cast<float>((24 - std::clamp(db, -24.0, 24.0)) / 48); };
        g.setFont(juce::FontOptions(11.0f));
        for (const int hz : {20, 50, 100, 200, 500, 1000, 2000, 5000, 10000, 20000}) {
            const auto x = xAt(hz);
            g.setColour(c.grid);
            g.drawVerticalLine(static_cast<int>(x), top, top + height);
            g.setColour(c.text.withAlpha(0.65f));
            const auto text = hz >= 1000 ? juce::String(hz / 1000) + "k" : juce::String(hz);
            g.drawText(text, juce::Rectangle<float>(x - 18, top + height + 1, 36, 15), juce::Justification::centred);
        }
        for (const int db : {-24, -12, 0, 12, 24}) {
            const auto y = responseY(db);
            g.setColour(c.grid);
            g.drawHorizontalLine(static_cast<int>(y), left, left + width);
            g.setColour(c.text.withAlpha(0.65f));
            g.drawText(juce::String(db), juce::Rectangle<float>(left - 34, y - 6, 27, 12), juce::Justification::centredRight);
        }
        const juce::Graphics::ScopedSaveState clip(g);
        g.reduceClipRegion(plot.expanded(1, 1));
        const auto rate = effect.analysisRate();
        drawSpectrum(g, spectrumBefore, juce::Colour(0xff90a5c3).withAlpha(0.55f), rate);
        drawSpectrum(g, spectrumAfter, juce::Colour(0xff8a82ff).withAlpha(0.8f), rate);
        juce::Path leftLine, rightLine;
        const auto settings = effect.readSettings();
        constexpr int points = 190;
        for (int i = 0; i <= points; ++i) {
            const auto proportion = static_cast<double>(i) / points;
            const auto hz = 20 * std::pow(1000.0, proportion);
            const auto x = left + width * static_cast<float>(proportion);
            const auto l = transfer(settings, rate, hz, {1.0, 0.0});
            const auto r = transfer(settings, rate, hz, {0.0, 1.0});
            const auto yl = responseY(10 * std::log10(std::max(1e-12, std::norm(l[0]) + std::norm(r[0]))));
            const auto yr = responseY(10 * std::log10(std::max(1e-12, std::norm(l[1]) + std::norm(r[1]))));
            if (i == 0) {
                leftLine.startNewSubPath(x, yl);
                rightLine.startNewSubPath(x, yr);
            } else {
                leftLine.lineTo(x, yl);
                rightLine.lineTo(x, yr);
            }
        }
        g.setColour(juce::Colour(0xfff0c77e));
        g.strokePath(rightLine, juce::PathStrokeType(1.25f));
        g.setColour(c.accent);
        g.strokePath(leftLine, juce::PathStrokeType(1.8f));
    }

    void resized() override
    {
        auto bounds = getLocalBounds().reduced(18, 14);
        auto header = bounds.removeFromTop(36);
        heading.setBounds(header.removeFromLeft(260));
        bypassButton.setBounds(header.removeFromRight(76));
        autoButton.setBounds(header.removeFromRight(95));
        peak.setBounds(header.removeFromRight(120).reduced(5, 0));
        auto foot = bounds.removeFromBottom(30);
        redo.setBounds(foot.removeFromRight(76).reduced(3, 2));
        undo.setBounds(foot.removeFromRight(76).reduced(3, 2));
        presetBar.setBounds(foot);
        auto strip = bounds.removeFromBottom(115);
        auto fields = strip.removeFromTop(28);
        selection.setBounds(fields.removeFromLeft(100));
        bandEnable.setBounds(fields.removeFromLeft(92));
        for (auto* field : {&kind, &channel, &slope})
            field->setBounds(fields.removeFromLeft(128).reduced(3, 2));
        std::array<juce::Slider*, 4> knobs{&freq, &dbValue, &qValue, &output};
        std::array<juce::Label*, 4> titles{&frequencyTitle, &gainTitle, &qTitle, &outputTitle};
        for (std::size_t i = 0; i < knobs.size(); ++i) {
            auto cell = strip.removeFromLeft(124).reduced(7, 0);
            titles[i]->setBounds(cell.removeFromTop(17));
            knobs[i]->setBounds(cell);
        }
        auto navigation = bounds.removeFromBottom(34);
        for (std::size_t i = 0; i < tabs.size(); ++i)
            tabs[i].setBounds(navigation.removeFromLeft(navigation.getWidth() / static_cast<int>(tabs.size() - i)).reduced(2, 4));
        plot = bounds.withTrimmedTop(16).withTrimmedBottom(27).withTrimmedLeft(38).withTrimmedRight(17);
    }

private:
    using State = juce::AudioProcessorValueTreeState;
    using SliderAttachment = State::SliderAttachment;
    using ComboAttachment = State::ComboBoxAttachment;
    using ButtonAttachment = State::ButtonAttachment;
    static constexpr int fftOrder = 11;
    static constexpr int fftSize = 1 << fftOrder;
    using Spectrum = std::array<float, fftSize * 2>;

    void attachToggle(juce::ToggleButton& button, std::size_t index, std::unique_ptr<ButtonAttachment>& attachment)
    {
        const auto& spec = parameterSpecs()[index];
        button.setTooltip(juce::String(spec.description));
        attachment = std::make_unique<ButtonAttachment>(effect.parameters, juce::String(spec.id), button);
    }

    void configureSlider(juce::Slider& knob, std::size_t index, std::unique_ptr<SliderAttachment>& attachment)
    {
        const auto& spec = parameterSpecs()[index];
        knob.setTooltip(juce::String(spec.name + " - " + spec.description));
        knob.setName(juce::String(spec.name));
        knob.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
        knob.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 83, 21);
        knob.setWantsKeyboardFocus(true);
        knob.setTextValueSuffix(spec.unit.empty() ? juce::String() : juce::String(" " + spec.unit));
        addAndMakeVisible(knob);
        attachment = std::make_unique<SliderAttachment>(effect.parameters, juce::String(spec.id), knob);
        knob.setDoubleClickReturnValue(true, spec.initial);
    }

    void attachChoice(juce::ComboBox& field, std::size_t index, std::unique_ptr<ComboAttachment>& attachment)
    {
        const auto& spec = parameterSpecs()[index];
        field.clear(juce::dontSendNotification);
        for (std::size_t i = 0; i < spec.choices.size(); ++i)
            field.addItem(juce::String(spec.choices[i]), 1 + static_cast<int>(i));
        field.setTooltip(juce::String(spec.description));
        field.setName(juce::String(spec.name));
        attachment = std::make_unique<ComboAttachment>(effect.parameters, juce::String(spec.id), field);
    }

    void select(std::size_t tab)
    {
        for (auto* a : {&frequencyAttachment, &gainAttachment, &qAttachment})
            a->reset();
        for (auto* a : {&typeAttachment, &routeAttachment, &slopeAttachment})
            a->reset();
        bandAttachment.reset();
        tabs[tab].setToggleState(true, juce::dontSendNotification);
        const auto cut = tab == 0 || tab == tabs.size() - 1;
        selection.setText(cut ? (tab == 0 ? "Low Cut" : "High Cut") : "Band " + juce::String(static_cast<int>(tab)), juce::dontSendNotification);
        for (auto* field : {&kind, &channel})
            field->setVisible(!cut);
        for (auto* knob : {&dbValue, &qValue})
            knob->setVisible(!cut);
        gainTitle.setVisible(!cut);
        qTitle.setVisible(!cut);
        slope.setVisible(cut);
        if (cut) {
            attachToggle(bandEnable, tab == 0 ? lowOn : highOn, bandAttachment);
            configureSlider(freq, tab == 0 ? lowHz : highHz, frequencyAttachment);
            attachChoice(slope, tab == 0 ? lowSlope : highSlope, slopeAttachment);
        } else {
            const auto band = tab - 1;
            attachToggle(bandEnable, bandIndex(band, enabled), bandAttachment);
            configureSlider(freq, bandIndex(band, frequency), frequencyAttachment);
            configureSlider(dbValue, bandIndex(band, gain), gainAttachment);
            configureSlider(qValue, bandIndex(band, q), qAttachment);
            attachChoice(kind, bandIndex(band, type), typeAttachment);
            attachChoice(channel, bandIndex(band, route), routeAttachment);
        }
    }

    void drawSpectrum(juce::Graphics& g, const Spectrum& spectrum, juce::Colour colour, double rate) const
    {
        juce::Path line;
        constexpr int points = 190;
        for (int i = 0; i <= points; ++i) {
            const auto proportion = static_cast<double>(i) / points;
            const auto hz = 20 * std::pow(1000.0, proportion);
            const auto bin = std::clamp(hz * fftSize / rate, 0.0, fftSize / 2.0 - 1);
            const auto index = static_cast<std::size_t>(bin);
            const auto amplitude = std::lerp(spectrum[index], spectrum[index + 1], static_cast<float>(bin - index));
            const auto db = juce::Decibels::gainToDecibels(amplitude * (2.0f / fftSize), -90.0f);
            const auto x = plot.getX() + static_cast<float>(proportion) * plot.getWidth();
            const auto y = plot.getY() + (1 - std::min(1.0f, (db + 90) / 90)) * plot.getHeight();
            if (i == 0)
                line.startNewSubPath(x, y);
            else
                line.lineTo(x, y);
        }
        g.setColour(colour);
        g.strokePath(line, juce::PathStrokeType(1.15f));
    }

    void timerCallback() override
    {
        TraceBlock packet;
        bool refreshed{};
        while (effect.trace.pop(packet)) {
            for (std::size_t i = 0; i < packet.before.size(); ++i) {
                before[head] = packet.before[i];
                after[head] = packet.after[i];
                head = (head + 1) % fftSize;
            }
            refreshed = true;
        }
        if (refreshed) {
            for (int i = 0; i < fftSize; ++i) {
                spectrumBefore[i] = before[(head + i) % fftSize];
                spectrumAfter[i] = after[(head + i) % fftSize];
            }
            for (auto* spectrum : {&spectrumBefore, &spectrumAfter}) {
                window.multiplyWithWindowingTable(spectrum->data(), fftSize);
                fft.performFrequencyOnlyForwardTransform(spectrum->data(), true);
            }
        }
        const auto db = juce::Decibels::gainToDecibels(effect.takeOutputPeak(), -90.0f);
        peak.setText(juce::String(db, 1) + " dBFS", juce::dontSendNotification);
        repaint();
    }

    Processor& effect;
    gui::Theme theme;
    juce::TooltipWindow tooltips;
    juce::Label heading{{}, "VSTi-FX Equalizer"}, selection, peak;
    juce::Label frequencyTitle{{}, "Frequency"}, gainTitle{{}, "Gain"}, qTitle{{}, "Q"}, outputTitle{{}, "Output"};
    juce::ToggleButton autoButton{"Auto Gain"}, bypassButton{"Bypass"}, bandEnable{"Enabled"};
    std::array<juce::TextButton, stripCount> tabs;
    juce::TextButton undo{"Undo"}, redo{"Redo"};
    juce::Slider freq, dbValue, qValue, output;
    juce::ComboBox kind, channel, slope;
    std::unique_ptr<SliderAttachment> frequencyAttachment, gainAttachment, qAttachment, outputAttachment;
    std::unique_ptr<ComboAttachment> typeAttachment, routeAttachment, slopeAttachment;
    std::unique_ptr<ButtonAttachment> bandAttachment, autos, bypassAttachment;
    gui::PresetBar presetBar;
    juce::Rectangle<int> plot;
    std::array<float, fftSize> before{}, after{};
    Spectrum spectrumBefore{}, spectrumAfter{};
    juce::dsp::FFT fft{fftOrder};
    juce::dsp::WindowingFunction<float> window{fftSize, juce::dsp::WindowingFunction<float>::hann, true};
    std::size_t head{};
};

} // namespace

juce::AudioProcessorEditor* Processor::createEditor() { return new Editor(*this); }

} // namespace vstifx::eq
