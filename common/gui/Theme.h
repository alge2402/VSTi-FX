#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

namespace vstifx::gui {

struct Palette {
    juce::Colour surface{0xff141820};
    juce::Colour panel{0xff1d242f};
    juce::Colour text{0xffe6edf5};
    juce::Colour accent{0xff6de2be};
    juce::Colour grid{0xff354252};
};

class Theme final : public juce::LookAndFeel_V4 {
public:
    Theme()
    {
        setColour(juce::ResizableWindow::backgroundColourId, palette.surface);
        setColour(juce::Label::textColourId, palette.text);
        setColour(juce::Slider::textBoxTextColourId, palette.text);
        setColour(juce::Slider::textBoxBackgroundColourId, palette.panel);
        setColour(juce::Slider::textBoxOutlineColourId, palette.grid);
        setColour(juce::Slider::trackColourId, palette.accent);
        setColour(juce::Slider::rotarySliderFillColourId, palette.accent);
        setColour(juce::Slider::rotarySliderOutlineColourId, palette.grid);
        setColour(juce::ComboBox::backgroundColourId, palette.panel);
        setColour(juce::ComboBox::textColourId, palette.text);
        setColour(juce::ComboBox::outlineColourId, palette.grid);
        setColour(juce::ToggleButton::textColourId, palette.text);
        setColour(juce::ToggleButton::tickColourId, palette.accent);
    }

    const Palette palette;
};

} // namespace vstifx::gui
