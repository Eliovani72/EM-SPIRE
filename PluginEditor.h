#pragma once
#include "PluginProcessor.h"
class EMSpireEditor : public juce::AudioProcessorEditor {
public: explicit EMSpireEditor(EMSpireProcessor&); void paint(juce::Graphics&) override; void resized() override;
private: EMSpireProcessor& proc; juce::Slider knobs[42]; juce::Label labels[42];
 std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> att[42];
 juce::Slider envSliders[12]; juce::TextButton prev{"<"}, next{">"}; juce::Label presetName;
 JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(EMSpireEditor)
};
