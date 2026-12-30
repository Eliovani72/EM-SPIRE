#pragma once
#include <JuceHeader.h>
struct ParamDef { const char* id; const char* name; float lo; float hi; float def; };
static const ParamDef kParams[42] = { {"p0", "Note", 0.0f, 1.0f, 0.5f},
{"p1", "Fine", 0.0f, 1.0f, 0.5f},
{"p2", "Ctrl A", 0.0f, 1.0f, 0.5f},
{"p3", "Ctrl B", 0.0f, 1.0f, 0.5f},
{"p4", "Phase", 0.0f, 1.0f, 0.5f},
{"p5", "Wave Ctrl", 0.0f, 1.0f, 0.5f},
{"p6", "OSC1 Vol", 0.0f, 1.0f, 0.5f},
{"p7", "OSC2 Vol", 0.0f, 1.0f, 0.5f},
{"p8", "OSC3 Vol", 0.0f, 1.0f, 0.5f},
{"p9", "OSC4 Vol", 0.0f, 1.0f, 0.5f},
{"p10", "Detune", 0.0f, 1.0f, 0.5f},
{"p11", "Density", 0.0f, 1.0f, 0.5f},
{"p12", "Width", 0.0f, 1.0f, 0.5f},
{"p13", "Pan", 0.0f, 1.0f, 0.5f},
{"p14", "Cut 1", 0.0f, 1.0f, 0.8f},
{"p15", "Res 1", 0.0f, 1.0f, 0.5f},
{"p16", "Keytrack", 0.0f, 1.0f, 0.5f},
{"p17", "Cut 2", 0.0f, 1.0f, 0.5f},
{"p18", "Res 2", 0.0f, 1.0f, 0.5f},
{"p19", "Balance", 0.0f, 1.0f, 0.5f},
{"p20", "Drive", 0.0f, 1.0f, 0.5f},
{"p21", "Bit", 0.0f, 1.0f, 0.5f},
{"p22", "Curve", 0.0f, 1.0f, 0.5f},
{"p23", "Shaper Mix", 0.0f, 1.0f, 0.5f},
{"p24", "FX Low", 0.0f, 1.0f, 0.5f},
{"p25", "FX High", 0.0f, 1.0f, 0.5f},
{"p26", "Dry Wet", 0.0f, 1.0f, 0.5f},
{"p27", "Glide", 0.0f, 1.0f, 0.5f},
{"p28", "Env1 Amount", 0.0f, 1.0f, 0.5f},
{"p29", "Env1 Curve", 0.0f, 1.0f, 0.5f},
{"p30", "Env1 Vel", 0.0f, 1.0f, 0.5f},
{"p31", "Env1 Key", 0.0f, 1.0f, 0.5f},
{"p32", "Env2 Amount", 0.0f, 1.0f, 0.5f},
{"p33", "Env2 Curve", 0.0f, 1.0f, 0.5f},
{"p34", "Env2 Vel", 0.0f, 1.0f, 0.5f},
{"p35", "Env2 Key", 0.0f, 1.0f, 0.5f},
{"p36", "LFO Rate", 0.0f, 1.0f, 0.5f},
{"p37", "LFO Amount", 0.0f, 1.0f, 0.5f},
{"p38", "LFO Phase", 0.0f, 1.0f, 0.5f},
{"p39", "Punch", 0.0f, 1.0f, 0.5f},
{"p40", "Velocity", 0.0f, 1.0f, 0.5f},
{"p41", "Volume", 0.0f, 1.0f, 0.8f} };
class EMSpireProcessor : public juce::AudioProcessor {
public:
 EMSpireProcessor(); ~EMSpireProcessor() override = default;
 void prepareToPlay(double,int) override; void releaseResources() override {}
 bool isBusesLayoutSupported(const BusesLayout&) const override;
 void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
 juce::AudioProcessorEditor* createEditor() override; bool hasEditor() const override { return true; }
 const juce::String getName() const override { return "EM Spire"; }
 bool acceptsMidi() const override { return true; } bool producesMidi() const override { return false; }
 bool isMidiEffect() const override { return false; } double getTailLengthSeconds() const override { return 2.0; }
 int getNumPrograms() override { return 300; } int getCurrentProgram() override { return currentProgram; }
 void setCurrentProgram(int) override; const juce::String getProgramName(int) override;
 void changeProgramName(int,const juce::String&) override {}
 void getStateInformation(juce::MemoryBlock&) override; void setStateInformation(const void*,int) override;
 juce::AudioProcessorValueTreeState apvts; int currentProgram=0;
private:
 struct Voice { bool active=false; int note=60; float vel=1, phase[8]={}, env=0, filt=0; bool releasing=false; };
 Voice voices[16]; double sr=44100; float lfoPhase=0;
 float p(int i) { return apvts.getRawParameterValue(kParams[i].id)->load(); }
 JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(EMSpireProcessor)
};
