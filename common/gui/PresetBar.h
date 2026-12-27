#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <functional>

namespace vstifx::gui {

class PresetBar final : public juce::Component {
public:
    struct Factory { juce::String category, name; std::function<void()> apply; };

    PresetBar(juce::AudioProcessor& owner, std::function<bool(const void*, int)> restore,
              std::vector<Factory> factories)
        : processor(owner), load(std::move(restore)), catalogue(std::move(factories)),
          folder(juce::File::getSpecialLocation(juce::File::userApplicationDataDirectory)
                     .getChildFile("VSTi-FX/Presets").getChildFile(owner.getName()))
    {
        for (auto* control : std::array<juce::Component*, 5>{&browser, &search, &importPreset, &exportPreset, &compare})
            addAndMakeVisible(control);
        search.setTextToShowWhenEmpty("Find preset", juce::Colour(0xff9caab9));
        search.onTextChange = [this] { rebuild(); };
        browser.setTextWhenNothingSelected("Presets");
        browser.onChange = [this] {
            const auto id = browser.getSelectedId();
            if (id > 0 && static_cast<std::size_t>(id) <= catalogue.size())
                catalogue[static_cast<std::size_t>(id - 1)].apply();
            if (id >= fileStart && id - fileStart < files.size())
                importFile(files[id - fileStart]);
        };
        importPreset.onClick = [this] { choose(false); };
        exportPreset.onClick = [this] { choose(true); };
        compare.onClick = [this] { switchState(); };
        compare.setTooltip("Switch between two settings snapshots");
        refresh();
    }

    void resized() override
    {
        auto strip = getLocalBounds();
        for (auto* button : {&compare, &exportPreset, &importPreset})
            button->setBounds(strip.removeFromRight(76).reduced(3, 2));
        search.setBounds(strip.removeFromRight(std::min(155, strip.getWidth() / 2)).reduced(3, 2));
        browser.setBounds(strip.reduced(3, 2));
    }

private:
    void refresh()
    {
        files = folder.findChildFiles(juce::File::findFiles, false, "*.vstifx");
        rebuild();
    }

    void rebuild()
    {
        browser.clear(juce::dontSendNotification);
        const auto term = search.getText().trim();
        const auto matches = [&](const juce::String& text) { return term.isEmpty() || text.containsIgnoreCase(term); };
        juce::String group;
        for (std::size_t i = 0; i < catalogue.size(); ++i) {
            const auto& entry = catalogue[i];
            if (!matches(entry.name + " " + entry.category))
                continue;
            if (group != entry.category) {
                group = entry.category;
                browser.addSectionHeading(group);
            }
            browser.addItem(entry.name, static_cast<int>(i + 1));
        }
        bool userGroup{};
        for (int i = 0; i < files.size(); ++i) {
            const auto name = files[i].getFileNameWithoutExtension();
            if (!matches(name))
                continue;
            if (!userGroup) {
                browser.addSectionHeading("User");
                userGroup = true;
            }
            browser.addItem(name, fileStart + i);
        }
    }

    void importFile(const juce::File& file)
    {
        juce::MemoryBlock data;
        if (file.getSize() > 0 && file.getSize() <= 64 * 1024 && file.loadFileAsData(data)
            && load(data.getData(), static_cast<int>(data.getSize()))) {
            browser.setText(file.getFileNameWithoutExtension(), juce::dontSendNotification);
        } else {
            browser.setText("Invalid preset", juce::dontSendNotification);
        }
    }

    void switchState()
    {
        auto& current = stateB ? b : a;
        auto& alternate = stateB ? a : b;
        processor.getStateInformation(current);
        if (alternate.isEmpty())
            alternate = current;
        if (load(alternate.getData(), static_cast<int>(alternate.getSize()))) {
            stateB = !stateB;
            compare.setButtonText(stateB ? "B / A" : "A / B");
        }
    }

    void choose(bool writing)
    {
        if (chooser != nullptr)
            return;
        if (writing && folder.createDirectory().failed()) {
            browser.setText("Preset folder unavailable", juce::dontSendNotification);
            return;
        }
        chooser = std::make_unique<juce::FileChooser>(writing ? "Export preset" : "Import preset",
            folder.isDirectory() ? folder : juce::File(), "*.vstifx");
        const auto mode = juce::FileBrowserComponent::canSelectFiles
            | (writing ? juce::FileBrowserComponent::saveMode | juce::FileBrowserComponent::warnAboutOverwriting
                       : juce::FileBrowserComponent::openMode);
        chooser->launchAsync(mode, [safe = juce::Component::SafePointer<PresetBar>(this), writing](const auto& dialog) {
            if (safe == nullptr)
                return;
            auto finishedChooser = std::move(safe->chooser);
            const auto file = dialog.getResult();
            if (file == juce::File())
                return;
            if (!writing) {
                safe->importFile(file);
                return;
            }
            juce::MemoryBlock data;
            safe->processor.getStateInformation(data);
            if (file.withFileExtension("vstifx").replaceWithData(data.getData(), data.getSize())) {
                safe->refresh();
                safe->browser.setText(file.getFileNameWithoutExtension(), juce::dontSendNotification);
            } else {
                safe->browser.setText("Export failed", juce::dontSendNotification);
            }
        });
    }

    juce::AudioProcessor& processor;
    std::function<bool(const void*, int)> load;
    std::vector<Factory> catalogue;
    juce::File folder;
    juce::Array<juce::File> files;
    juce::ComboBox browser;
    juce::TextEditor search;
    juce::TextButton importPreset{"Import"}, exportPreset{"Export"}, compare{"A / B"};
    std::unique_ptr<juce::FileChooser> chooser;
    juce::MemoryBlock a, b;
    bool stateB{};
    static constexpr int fileStart = 10000;
};

} // namespace vstifx::gui
