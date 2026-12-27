#pragma once

#include "Theme.h"
#include "PresetBar.h"
#include "parameters/Parameters.h"

#include <juce_audio_processors/juce_audio_processors.h>
#include <functional>

namespace vstifx::gui {

class ParameterPanel final : public juce::AudioProcessorEditor, private juce::Timer,
                             private juce::FocusChangeListener {
public:
    using State = juce::AudioProcessorValueTreeState;
    struct Meter {
        juce::String label;
        float maximum{1};
        std::function<float()> read;
        std::function<juce::String()> details;
        bool peakAmplitude{};
    };

    ParameterPanel(juce::AudioProcessor& processor, State& state, juce::UndoManager& history,
                   const std::vector<ParameterSpec>& specs, Meter display,
                   std::unique_ptr<juce::Component> feature = {}, std::size_t visibleCount = 0,
                   std::unique_ptr<PresetBar> presetTools = {})
        : AudioProcessorEditor(processor), meter(std::move(display)), tooltips(this), featurePanel(std::move(feature)),
          presetBar(std::move(presetTools))
    {
        setLookAndFeel(&theme);
        heading.setText(processor.getName() + "  " JucePlugin_VersionString, juce::dontSendNotification);
        heading.setFont(juce::FontOptions(23.0f).withStyle("Bold"));
        for (auto* component : std::array<juce::Component*, 3>{&heading, &undo, &redo})
            addAndMakeVisible(component);
        if (meter.read)
            addAndMakeVisible(meterText);
        undo.onClick = [&history] { history.undo(); };
        redo.onClick = [&history] { history.redo(); };
        meterText.setJustificationType(juce::Justification::centredRight);
        const auto visible = visibleCount > 0 ? std::min(visibleCount, specs.size()) : specs.size();
        rows.reserve(visible);
        grid.draw = [this](juce::Graphics& g) { paintRows(g); };
        viewport.setViewedComponent(&grid, false);
        viewport.setScrollBarsShown(true, false);
        addAndMakeVisible(viewport);
        if (featurePanel)
            addAndMakeVisible(*featurePanel);
        if (presetBar)
            addAndMakeVisible(*presetBar);
        for (std::size_t index = 0; index < visible; ++index) {
            const auto& spec = specs[index];
            auto row = std::make_unique<Row>();
            const juce::String id(spec.id), name(spec.name), description(spec.description);
            row->label.setText(name, juce::dontSendNotification);
            row->label.setJustificationType(juce::Justification::centred);
            grid.addAndMakeVisible(row->label);
            if (spec.scale == Scale::choice) {
                for (std::size_t i = 0; i < spec.choices.size(); ++i)
                    row->choice.addItem(juce::String(spec.choices[i]), 1 + static_cast<int>(i));
                row->choice.setTooltip(description);
                row->choice.setName(name);
                grid.addAndMakeVisible(row->choice);
                row->choiceBinding = std::make_unique<State::ComboBoxAttachment>(state, id, row->choice);
            } else if (spec.scale == Scale::toggle) {
                row->toggle.setButtonText("On");
                row->toggle.setName(name);
                row->toggle.setTooltip(description);
                grid.addAndMakeVisible(row->toggle);
                row->toggleBinding = std::make_unique<State::ButtonAttachment>(state, id, row->toggle);
            } else {
                row->slider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
                row->slider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 85, 21);
                row->slider.setWantsKeyboardFocus(true);
                row->slider.setName(name);
                row->slider.setTooltip(description);
                grid.addAndMakeVisible(row->slider);
                row->sliderBinding = std::make_unique<State::SliderAttachment>(state, id, row->slider);
                row->slider.setDoubleClickReturnValue(true, spec.initial);
            }
            rows.push_back(std::move(row));
        }
        setResizable(true, true);
        const auto rowCount = static_cast<int>((rows.size() + columns - 1) / columns);
        const auto extraHeight = (featurePanel ? 205 : 0) + (presetBar ? 33 : 0) - (meter.read ? 0 : 30);
        setResizeLimits(645, 105 + cellHeight + extraHeight, 1250, 1000);
        setSize(790, std::min(505, 105 + rowCount * cellHeight + extraHeight));
        juce::Desktop::getInstance().addFocusChangeListener(this);
        if (meter.read)
            startTimerHz(30);
    }

    ~ParameterPanel() override
    {
        stopTimer();
        juce::Desktop::getInstance().removeFocusChangeListener(this);
        setLookAndFeel(nullptr);
    }

    void paint(juce::Graphics& g) override
    {
        g.fillAll(theme.palette.surface);
        if (!meter.read)
            return;
        g.setColour(theme.palette.panel);
        g.fillRoundedRectangle(meterBounds.toFloat(), 4);
        g.setColour(theme.palette.accent);
        const auto proportion = std::clamp(current / meter.maximum, 0.0f, 1.0f);
        auto bar = meterBounds.toFloat();
        bar.setWidth(bar.getWidth() * proportion);
        g.fillRoundedRectangle(bar, 4);
    }

    void resized() override
    {
        auto area = getLocalBounds().reduced(16);
        auto header = area.removeFromTop(34);
        redo.setBounds(header.removeFromRight(70).reduced(2));
        undo.setBounds(header.removeFromRight(70).reduced(2));
        heading.setBounds(header);
        if (presetBar)
            presetBar->setBounds(area.removeFromTop(33));
        if (meter.read) {
            auto meterRow = area.removeFromBottom(30);
            meterText.setBounds(meterRow.removeFromRight(meter.details ? 345 : 175));
            meterBounds = meterRow.reduced(3, 10);
        }
        area.reduce(0, 4);
        if (featurePanel)
            featurePanel->setBounds(area.removeFromTop(205).reduced(3, 4));
        const auto rowCount = std::max(1, static_cast<int>((rows.size() + columns - 1) / columns));
        viewport.setBounds(area);
        const auto gridHeight = std::max(area.getHeight(), rowCount * cellHeight);
        const auto scrollBar = gridHeight > area.getHeight() ? viewport.getScrollBarThickness() : 0;
        grid.setSize(std::max(1, area.getWidth() - scrollBar), gridHeight);
        area = grid.getLocalBounds();
        const auto w = area.getWidth() / columns, h = area.getHeight() / rowCount;
        for (std::size_t i = 0; i < rows.size(); ++i) {
            auto& row = *rows[i];
            const auto x = area.getX() + static_cast<int>(i % columns) * w;
            const auto y = area.getY() + static_cast<int>(i / columns) * h;
            row.bounds = juce::Rectangle<int>(x, y, w, h).reduced(3);
            auto cell = row.bounds.reduced(7, 3);
            row.label.setBounds(cell.removeFromTop(21));
            row.slider.setBounds(cell);
            row.choice.setBounds(cell.withSizeKeepingCentre(cell.getWidth(), 28));
            row.toggle.setBounds(cell.withSizeKeepingCentre(55, 28));
        }
    }

private:
    void globalFocusChanged(juce::Component* focused) override
    {
        if (focused == nullptr || !grid.isParentOf(focused))
            return;
        const auto bounds = grid.getLocalArea(focused, focused->getLocalBounds());
        const auto visible = viewport.getViewArea();
        if (bounds.getY() < visible.getY())
            viewport.setViewPosition(0, bounds.getY());
        else if (bounds.getBottom() > visible.getBottom())
            viewport.setViewPosition(0, bounds.getBottom() - visible.getHeight());
    }

    void paintRows(juce::Graphics& g)
    {
        g.setColour(theme.palette.panel);
        for (const auto& row : rows)
            g.fillRoundedRectangle(row->bounds.toFloat(), 6);
    }

    void timerCallback() override
    {
        current = std::max(meter.read(), current * 0.86f);
        const auto displayed = meter.peakAmplitude ? juce::Decibels::gainToDecibels(current, -120.0f) : current;
        auto text = meter.label + "  " + juce::String(displayed, 1) + (meter.peakAmplitude ? " dBFS" : " dB");
        if (meter.details)
            text += "   |   " + meter.details();
        meterText.setText(text, juce::dontSendNotification);
        repaint(meterBounds);
    }

    struct Row {
        juce::Rectangle<int> bounds;
        juce::Label label;
        juce::Slider slider;
        juce::ComboBox choice;
        juce::ToggleButton toggle;
        std::unique_ptr<State::SliderAttachment> sliderBinding;
        std::unique_ptr<State::ComboBoxAttachment> choiceBinding;
        std::unique_ptr<State::ButtonAttachment> toggleBinding;
    };

    struct Grid final : juce::Component {
        std::function<void(juce::Graphics&)> draw;
        void paint(juce::Graphics& g) override { if (draw) draw(g); }
    };

    static constexpr int columns = 5;
    static constexpr int cellHeight = 88;
    Theme theme;
    Meter meter;
    juce::TooltipWindow tooltips;
    juce::Label heading, meterText;
    juce::TextButton undo{"Undo"}, redo{"Redo"};
    Grid grid;
    juce::Viewport viewport;
    std::vector<std::unique_ptr<Row>> rows;
    std::unique_ptr<juce::Component> featurePanel;
    std::unique_ptr<PresetBar> presetBar;
    juce::Rectangle<int> meterBounds;
    float current{};
};

} // namespace vstifx::gui
