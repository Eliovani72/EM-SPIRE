#include "PluginEditor.h"
EMSpireEditor::EMSpireEditor(EMSpireProcessor& p):AudioProcessorEditor(&p),proc(p){
 for(int i=0;i<42;i++){ knobs[i].setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
  knobs[i].setTextBoxStyle(juce::Slider::NoTextBox,false,0,0);
  knobs[i].setColour(juce::Slider::rotarySliderFillColourId,juce::Colours::orange);
  addAndMakeVisible(knobs[i]); labels[i].setText(kParams[i].name,juce::dontSendNotification);
  labels[i].setFont(9.0f); labels[i].setJustificationType(juce::Justification::centred); addAndMakeVisible(labels[i]);
  att[i]=std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(proc.apvts,kParams[i].id,knobs[i]); }
 for(auto &s:envSliders){ s.setSliderStyle(juce::Slider::LinearVertical); s.setTextBoxStyle(juce::Slider::NoTextBox,false,0,0); s.setRange(0,1,0.001); s.setValue(0.5); addAndMakeVisible(s); }
 addAndMakeVisible(prev); addAndMakeVisible(next); addAndMakeVisible(presetName);
 presetName.setText(proc.getProgramName(0)+"  1/300",juce::dontSendNotification);
 auto change=[this](int d){ int n=(proc.currentProgram+d+300)%300; proc.setCurrentProgram(n);
   presetName.setText(proc.getProgramName(n)+"  "+juce::String(n+1)+"/300",juce::dontSendNotification); };
 prev.onClick=[change]{change(-1);}; next.onClick=[change]{change(1);};
 setResizable(true,true); setSize(1180,620);
}
void EMSpireEditor::paint(juce::Graphics& g){
 g.fillAll(juce::Colour(0xffd8d5cf)); g.setColour(juce::Colour(0xff2b4a5a)); g.setFont(22.0f);
 g.drawText("EM SPIRE",getWidth()-190,8,170,30,juce::Justification::right);
 const char* mods[10]={"OSC","MIXER / UNISON","FILTER 1 & 2","SHAPER","FX","GLIDE","ENV 1","ENV 2","LFO / STEP","MASTER"};
 g.setFont(11.0f);
 for(int i=0;i<10;i++){ int col=i%5,row=i/5; auto r=juce::Rectangle<int>(8+col*((getWidth()-16)/5),48+row*((getHeight()-60)/2),(getWidth()-16)/5-6,(getHeight()-60)/2-6);
  g.setColour(juce::Colour(0xffe6e3dd)); g.fillRoundedRectangle(r.toFloat(),6);
  g.setColour(juce::Colours::darkgrey); g.drawRoundedRectangle(r.toFloat(),6,1);
  g.setColour(juce::Colour(0xff2b4a5a)); g.drawText(mods[i],r.removeFromTop(18),juce::Justification::centred); }
}
void EMSpireEditor::resized(){
 prev.setBounds(10,8,34,28); next.setBounds(48,8,34,28); presetName.setBounds(90,8,360,28);
 int counts[10]={6,8,6,4,3,1,4,4,3,3}; int idx=0;
 for(int m=0;m<10;m++){ int col=m%5,row=m/5; int x=8+col*((getWidth()-16)/5), y=48+row*((getHeight()-60)/2);
  int w=(getWidth()-16)/5-6,h=(getHeight()-60)/2-6; int perRow=counts[m]>4?4:counts[m];
  for(int k=0;k<counts[m];k++,idx++){ int kx=x+8+(k%perRow)*((w-16)/juce::jmax(1,perRow));
   int ky=y+26+(k/perRow)*((h-90)/2); int ks=juce::jmin(54,(w-16)/juce::jmax(1,perRow)-6);
   knobs[idx].setBounds(kx,ky,ks,ks); labels[idx].setBounds(kx-4,ky+ks,ks+8,14); }
  if(m==6||m==7) for(int s2=0;s2<6;s2++) envSliders[(m-6)*6+s2].setBounds(x+10+s2*((w-20)/6),y+h-78,(w-20)/6-4,62);
 }
}
