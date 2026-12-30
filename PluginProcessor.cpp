#include "PluginProcessor.h"
#include "PluginEditor.h"
static juce::AudioProcessorValueTreeState::ParameterLayout makeLayout(){
 juce::AudioProcessorValueTreeState::ParameterLayout l;
 for(auto &d:kParams) l.add(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID{d.id,1},d.name,juce::NormalisableRange<float>(d.lo,d.hi),d.def));
 return l;
}
EMSpireProcessor::EMSpireProcessor():AudioProcessor(BusesProperties().withOutput("Output",juce::AudioChannelSet::stereo(),true)),apvts(*this,nullptr,"PARAMS",makeLayout()){}
void EMSpireProcessor::prepareToPlay(double s,int){sr=s;}
bool EMSpireProcessor::isBusesLayoutSupported(const BusesLayout& l) const { return l.getMainOutputChannelSet()==juce::AudioChannelSet::stereo(); }
const juce::String EMSpireProcessor::getProgramName(int i){
 const char* cat[5]={"LD Lead","PL Pluck","BS Bass","SW Superwave","PD Pad"}; int counts[5]={70,60,50,50,70}; int n=i;
 for(int c=0;c<5;c++){ if(n<counts[c]) return juce::String(cat[c])+" "+juce::String(n+1).paddedLeft('0',3); n-=counts[c]; } return "Preset";
}
void EMSpireProcessor::setCurrentProgram(int i){
 currentProgram=juce::jlimit(0,299,i); juce::Random r(currentProgram*7919+13);
 for(int k=0;k<42;k++){ float v=0.15f+r.nextFloat()*0.7f;
  if(currentProgram<70){ v=(k==14?0.75f+r.nextFloat()*0.25f:v); } // leads brillantes
  else if(currentProgram<130){ v=(k==28?0.15f:v); } // plucks cortos
  else if(currentProgram<180){ v=(k==12?0.1f:v); } // bajos centrados
  else if(currentProgram<230){ v=(k==11?0.8f+r.nextFloat()*0.2f:v); } // superwaves densas
  else { v=(k==14?0.35f+r.nextFloat()*0.3f:v); } // pads suaves
  if(k==41)v=0.8f; if(auto* par=apvts.getParameter(kParams[k].id)) par->setValueNotifyingHost(v);
 }
}
void EMSpireProcessor::processBlock(juce::AudioBuffer<float>& buf, juce::MidiBuffer& midi){
 juce::ScopedNoDenormals noDenormals; buf.clear();
 for(auto meta:midi){ auto m=meta.getMessage();
  if(m.isNoteOn()){ Voice* v=&voices[0]; for(auto &x:voices) if(!x.active){v=&x;break;}
   v->active=true; v->releasing=false; v->note=m.getNoteNumber(); v->vel=m.getVelocity()/127.0f; v->env=0;
   for(auto &ph:v->phase) ph=0; }
  if(m.isNoteOff()) for(auto &x:voices) if(x.active&&x.note==m.getNoteNumber()) x.releasing=true;
 }
 float cut=200.0f+std::pow(p(14),2.0f)*12000.0f; float alpha=juce::jlimit(0.001f,1.0f,(float)(1-std::exp(-2*juce::MathConstants<double>::pi*cut/sr)));
 float detune=(p(10)-0.5f)*0.04f; int unison=1+(int)(p(11)*6.99f);
 float atk=0.001f+p(28)*0.5f, rel=0.05f+p(32)*1.5f;
 for(int s=0;s<buf.getNumSamples();s++){ float out=0;
  lfoPhase+=(float)(p(36)*8.0/sr); if(lfoPhase>1)lfoPhase-=1;
  for(auto &v:voices){ if(!v.active) continue;
   v.env += v.releasing? -(float)(1.0/(rel*sr)) : (float)(1.0/(atk*sr)); v.env=juce::jlimit(0.0f,1.0f,v.env);
   if(v.releasing&&v.env<=0){v.active=false;continue;}
   double f=440.0*std::pow(2.0,(v.note-69)/12.0); float sig=0;
   float vols[4]={p(6),p(7),p(8),p(9)};
   for(int o=0;o<4;o++) for(int u=0;u<unison;u++){ int idx=(o*2+u)%8;
     v.phase[idx]+=(float)(f*(1.0+(u-(unison-1)/2.0)*detune)*(o==3?0.5:o==2?2.0:1.0)/sr); if(v.phase[idx]>1)v.phase[idx]-=1;
     float saw=v.phase[idx]*2-1; sig+=saw*vols[o]/(float)unison; }
   sig*=0.18f*v.vel*v.env; v.filt+=alpha*(sig-v.filt); out+=v.filt;
  }
  out=std::tanh(out*(1.0f+p(20)*2.0f))*p(41);
  buf.setSample(0,s,out); if(buf.getNumChannels()>1) buf.setSample(1,s,out);
 }
}
juce::AudioProcessorEditor* EMSpireProcessor::createEditor(){ return new EMSpireEditor(*this); }
void EMSpireProcessor::getStateInformation(juce::MemoryBlock& d){ auto s=apvts.copyState(); std::unique_ptr<juce::XmlElement> x(s.createXml()); copyXmlToBinary(*x,d); }
void EMSpireProcessor::setStateInformation(const void* d,int sz){ std::unique_ptr<juce::XmlElement> x(getXmlFromBinary(d,sz)); if(x) apvts.replaceState(juce::ValueTree::fromXml(*x)); }
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter(){ return new EMSpireProcessor(); }
