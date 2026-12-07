// Common realtime/offline sampler and master path. MIT.
#pragma once
#include "Core.h"
#include "Fx.h"
#include "dsp/wav.h"
namespace crate {
struct AudioBank {uint64_t generation=0;Kit kit;std::array<dsp::WavData,16>wav;std::array<float,16>peaks{};};
struct AudioVoice {double head=0;float velocity=0,env=0;bool active=false;};
struct VoiceControls {std::array<double,16>increment{};std::array<float,16>gain{},decay{};};
inline void mixFrame(const AudioBank&bank,std::array<AudioVoice,16>&voices,const VoiceControls&ctl,FxRack&fx,float&left,float&right,const std::array<float,16>*gate=nullptr){
 left=right=0;float sendL=0,sendR=0;
 for(int p=0;p<16;++p){auto&v=voices[p];float l=0,r=0;if(v.active){const auto&w=bank.wav[p];size_t index=size_t(v.head);if(index>=w.numFrames()||v.env<.00005f)v.active=false;else{size_t next=std::min(index+1,w.numFrames()-1);float fract=float(v.head-index),edge=std::min(1.f,float(v.head/32.))*std::min(1.f,float((w.numFrames()-v.head)/64.)),amp=v.velocity*v.env*ctl.gain[p]*edge;const auto&a=w.channels[0];const auto&b=w.channels[w.numChannels()>1?1:0];l=(a[index]+(a[next]-a[index])*fract)*amp;r=(b[index]+(b[next]-b[index])*fract)*amp;v.head+=ctl.increment[p];v.env*=ctl.decay[p];}}
  fx.pad(p,l,r,sendL,sendR,gate?(*gate)[p]:1.f);left+=l;right+=r;
 }
 fx.master(left,right,sendL,sendR);
}
inline void triggerVoice(const AudioBank&bank,std::array<AudioVoice,16>&voices,int pad,float velocity){int choke=bank.kit.pads[pad].choke;if(choke)for(int j=0;j<16;++j)if(bank.kit.pads[j].choke==choke)voices[j].active=false;voices[pad]={0,velocity,1,true};}
}
