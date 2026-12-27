#include "Meter.h"
#include "Parameters.h"
#include "gui/Theme.h"
#include "parameters/EffectProcessor.h"

namespace vstifx::meter {
namespace {

struct Display {
    std::array<float, 8> values{};
    std::uint64_t clipped{};
};

class Editor final : public juce::AudioProcessorEditor, private juce::Timer {
public:
    Editor(juce::AudioProcessor& owner, std::function<Display()> measure, std::function<void()> clear)
        : AudioProcessorEditor(owner), read(std::move(measure))
    {
        setLookAndFeel(&theme);
        heading.setText(owner.getName() + "  " JucePlugin_VersionString, juce::dontSendNotification);
        addAndMakeVisible(heading);
        heading.setFont(juce::FontOptions(23.0f).withStyle("Bold"));
        addAndMakeVisible(resetButton);
        resetButton.onClick = std::move(clear);
        resetButton.setTooltip("Clear peaks, loudness history and clipping count");
        setResizable(true, true);
        setResizeLimits(530, 338, 940, 650);
        setSize(640, 380);
        startTimerHz(18);
    }

    ~Editor() override { stopTimer(); setLookAndFeel(nullptr); }

    void paint(juce::Graphics& g) override
    {
        g.fillAll(theme.palette.surface);
        const std::array names{"Sample Peak", "True Peak", "RMS", "Momentary", "Short-Term", "Integrated", "Loudness Range", "Correlation", "Clipped Frames"};
        const std::array units{" dBFS", " dBTP", " dBFS", " LUFS", " LUFS", " LUFS", " LU", "", ""};
        const auto content = getLocalBounds().reduced(12).withTrimmedTop(53);
        for (std::size_t i = 0; i < names.size(); ++i) {
            const auto width = content.getWidth() / 3, height = content.getHeight() / 3;
            auto tile = juce::Rectangle<int>(content.getX() + static_cast<int>(i % 3) * width,
                content.getY() + static_cast<int>(i / 3) * height, width, height).reduced(4);
            g.setColour(theme.palette.panel);
            g.fillRoundedRectangle(tile.toFloat(), 6);
            tile.reduce(9, 7);
            g.setFont(juce::FontOptions(13.0f));
            g.setColour(theme.palette.text);
            g.drawText(names[i], tile.removeFromTop(22), juce::Justification::centredLeft);
            g.setFont(juce::FontOptions(26.0f).withStyle("Bold"));
            g.setColour(i == 8 && current.clipped > 0 ? juce::Colour(0xffff9a87) : theme.palette.accent);
            const auto text = i == 8 ? juce::String(static_cast<juce::uint64>(current.clipped))
                : juce::String(current.values[i], i == 7 ? 2 : 1) + units[i];
            g.drawFittedText(text, tile, juce::Justification::centredLeft, 1);
        }
    }

    void resized() override
    {
        auto header = getLocalBounds().reduced(16).removeFromTop(35);
        resetButton.setBounds(header.removeFromRight(110));
        heading.setBounds(header);
    }

private:
    void timerCallback() override { current = read(); repaint(); }
    gui::Theme theme;
    std::function<Display()> read;
    juce::Label heading;
    juce::TextButton resetButton{"Reset"};
    Display current;
};

class Processor final : public EffectProcessor {
public:
    Processor()
        : EffectProcessor(BusesProperties().withInput("Input", juce::AudioChannelSet::stereo(), true)
                                           .withOutput("Output", juce::AudioChannelSet::stereo(), true),
                          "VSTi-FX Meter", "VSTiFXMeter", parameterSpecs()) {}

    juce::AudioProcessorEditor* createEditor() override
    {
        return new Editor(*this, [this] {
            Display display;
            for (std::size_t i = 0; i < metrics.size(); ++i)
                display.values[i] = metrics[i].load(std::memory_order_relaxed);
            display.clipped = clips.load(std::memory_order_relaxed);
            return display;
        }, [this] { clear.store(true, std::memory_order_relaxed); });
    }

    void prepareToPlay(double rate, int) override { engine.prepare(rate); publish(); }
    void reset() override { engine.reset(); previousReset = false; publish(); }
    void processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&) override { render(buffer); }
    void processBlock(juce::AudioBuffer<double>& buffer, juce::MidiBuffer&) override { render(buffer); }

private:
    void publish() noexcept
    {
        const auto now = engine.readings();
        const auto toDb = [](double gain) {
            return static_cast<float>(std::max(-120.0, 20 * std::log10(std::max(1e-6, gain))));
        };
        const std::array counters{toDb(now.samplePeak), toDb(now.truePeak), toDb(now.rms), static_cast<float>(now.momentary),
            static_cast<float>(now.shortTerm), static_cast<float>(now.integrated), static_cast<float>(now.lra),
            static_cast<float>(now.correlation)};
        for (std::size_t i = 0; i < metrics.size(); ++i)
            metrics[i].store(counters[i], std::memory_order_relaxed);
        clips.store(now.clipped, std::memory_order_relaxed);
    }

    template <class T>
    void render(juce::AudioBuffer<T>& buffer) noexcept
    {
        if (buffer.getNumChannels() == 0)
            return;
        juce::ScopedNoDenormals noDenormals;
        const auto command = on(0);
        const auto button = clear.exchange(false, std::memory_order_relaxed);
        if ((command && !previousReset) || button)
            engine.reset();
        previousReset = command;
        if (on(1)) {
            if (engine.hasUpdate())
                publish();
            return;
        }
        const auto mono = getMainBusNumOutputChannels() == 1 || buffer.getNumChannels() == 1;
        auto* l = buffer.getWritePointer(0);
        auto* r = mono ? nullptr : buffer.getWritePointer(1);
        const auto evaluate = [](T& v) {
            if (!std::isfinite(v))
                v = T{};
            return std::clamp(static_cast<double>(v), -1e12, 1e12);
        };
        for (int i = 0; i < buffer.getNumSamples(); ++i) {
            const auto first = evaluate(l[i]);
            engine.process({first, r ? evaluate(r[i]) : first}, mono);
        }
        if (engine.hasUpdate())
            publish();
    }

    Engine engine;
    std::array<std::atomic<float>, 8> metrics{};
    std::atomic<std::uint64_t> clips{};
    std::atomic<bool> clear{};
    bool previousReset{};
};

} // namespace
} // namespace vstifx::meter

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new vstifx::meter::Processor(); }
