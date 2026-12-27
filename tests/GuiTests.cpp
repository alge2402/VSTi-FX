#include "gui/Theme.h"

int main()
{
    const juce::ScopedJuceInitialiser_GUI juce;
    const vstifx::gui::Theme theme;
    return theme.findColour(juce::Label::textColourId) != theme.palette.text
        || theme.findColour(juce::Slider::rotarySliderFillColourId) != theme.palette.accent;
}
