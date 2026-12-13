// Original six-operator phase-modulation drum engine. SDK utilities are MIT.
#pragma once
#include "dsp/math.h"
#include "Routing.h"
#include "dsp/noise.h"
#include "dsp/onepole.h"
#include <array>
#include <algorithm>
namespace ion {
constexpr int Pads=16, Ops=6, Fields=12, Stride=176;
enum Macro {Pitch,Tone,Shape,Feedback,Attack,Decay,Punch,Bend,Metal,Noise,Drive,Filter,Level,Pan,Send,Choke};
enum OF {Enabled,Mode,Ratio,Fixed,Fine,OpLevel,OpAttack,OpDecay,Release,Wave,Velocity,Phase};
using Raw=std::array<float,Stride>;
inline int op(int n,int f){return 32+n*Fields+f;}
inline int opLock(int n,int f){return 104+n*Fields+f;}
constexpr int roles[16]={0,1,0,1,2,3,4,5,6,6,7,8,9,10,11,12};
constexpr const char* padNames[16]={"KICK","SNARE","KICK 2","SNARE 2","CLOSED HAT","OPEN HAT","RIDE","CRASH","PERC","PERC","RIM","CLAP","METAL","BELL","TOM","FX"};
inline Raw initial(int pad){
 Raw r{};int role=roles[pad];
 r[Tone]=role==0?18:55;r[Shape]=20;r[Feedback]=role==0?8:30;
 r[Attack]=.4f;r[Decay]=role==0?420:(role==2?90:(role==3?650:280));
 r[Punch]=55;r[Bend]=role==0?30:5;r[Metal]=role>=2?48:12;
 r[Noise]=(role==1||role==8)?60:(role==2?35:4);r[Drive]=12;r[Filter]=14000;
 r[Level]=-9;r[Pan]=pad==4?-15:(pad==5?15:0);r[Send]=10;r[Choke]=(role==2||role==3)?1:0;
 r[29]=float(role);r[30]=role==0?0:(role==10?3:1);
 for(int n=0;n<Ops;++n){int b=op(n,0);r[b+Enabled]=(n<4||role==9||role==10)?1:0;
 r[b+Ratio]=(n%2==0)?1:2;r[b+Fixed]=220;r[b+OpLevel]=n==0?90:65;
 r[b+OpAttack]=.2f;r[b+OpDecay]=n%2?100:350;r[b+Release]=80;r[b+Velocity]=65;}
 return r;
}
struct Patch {
 float inc[6]{},lev[6]{},atk[6]{},dec[6]{},rel[6]{},phase[6]{},vel[6]{};
 int wave[6]{};bool enabled[6]{};
 float ampDecay=0,attack=0,bend=0,pitchDecay=0,index=0,feedback=0,noise=0,drive=0,cutoff=1;
 float gl=0,gr=0,send=0,punch=0;int algorithm=0,choke=0,role=0,material=0;
 float rebound=0,bounceDecay=0,exciteDecay=0,modeA[3]{},modeB[3]{},modeGain[3]{};
};
inline float decayCoeff(float ms,float sr){return std::exp(-6.907755f/(std::max(1.f,ms)*.001f*sr));}
inline Patch compile(const Raw&r,float sr,int material=0){
 using namespace mpc::dsp;Patch p;int role=int(r[29]);p.role=role;p.material=std::clamp(material,0,2);
 float base=role==0?48:(role==1?170:(role==2||role==3?1800:(role==11?110:440)));
 base*=semitonesToRatio(r[Pitch]);p.algorithm=std::clamp(int(r[30]),0,7);
 p.index=.05f+r[Tone]*.023f;p.feedback=r[Feedback]*.007f;p.punch=r[Punch]*.01f;
 p.bend=semitonesToRatio(r[Bend])-1;p.pitchDecay=decayCoeff(15+120*(1-p.punch),sr);
 p.ampDecay=decayCoeff(r[Decay],sr);p.attack=1/std::max(1.f,r[Attack]*.001f*sr);
 p.noise=r[Noise]*.01f;p.drive=1+r[Drive]*.09f;
 p.cutoff=1-std::exp(-kTwoPi*std::min(r[Filter],sr*.4f)/sr);
 float gain=dbToGain(r[Level])*.4f;equalPowerPan(r[Pan]*.01f,p.gl,p.gr);p.gl*=gain;p.gr*=gain;
 p.send=r[Send]*.01f;p.choke=int(r[Choke]);
 for(int n=0;n<Ops;++n){int b=op(n,0);p.enabled[n]=r[b+Enabled]>.5f;
 float ratio=r[b+Ratio]*(1+r[Shape]*.005f*(n%3))*(1+r[Metal]*.0037f*n);
 float hz=(r[b+Mode]>.5f?r[b+Fixed]:base*ratio)*centsToRatio(r[b+Fine]);
 p.inc[n]=std::min(hz,sr*.3f)/sr;p.lev[n]=r[b+OpLevel]*.01f;
 p.atk[n]=1/std::max(1.f,r[b+OpAttack]*.001f*sr);
 p.dec[n]=decayCoeff(r[b+OpDecay],sr);p.rel[n]=decayCoeff(r[b+Release],sr);
 p.wave[n]=int(r[b+Wave]);p.vel[n]=r[b+Velocity]*.01f;p.phase[n]=r[b+Phase]/360;}
 if(p.material==1){ // Rubber: fast fall plus a slower, undershooting rebound.
  p.index*=.62f;p.feedback=std::min(.25f,p.feedback);p.noise*=.25f;
  p.bend=semitonesToRatio(std::min(24.f,r[Bend]))-1;
  p.pitchDecay=decayCoeff(18+35*(1-p.punch),sr);p.rebound=.08f+r[Shape]*.003f;
  p.bounceDecay=decayCoeff(90+170*(1-p.punch),sr);
 }
 if(p.material==2){ // Metal: FM strike excites three independently damped modes.
  p.exciteDecay=decayCoeff(3+9*(1-p.punch),sr);p.noise*=.35f;
  const float ratios[3]={2.13f,3.77f,5.41f};
  for(int i=0;i<3;++i){float hz=std::clamp(base*ratios[i]*(1+r[Metal]*.003f*i),35.f,sr*.35f);
   float radius=decayCoeff(std::clamp(r[Decay]*(.65f+.25f*i),30.f,2400.f),sr);
   p.modeA[i]=2*radius*std::cos(kTwoPi*hz/sr);p.modeB[i]=-radius*radius;p.modeGain[i]=(1-radius)*4;
  }
 }
 return p;
}
struct Voice {
 Patch p;float phase[6]{},env[6]{},last[6]{},amp=1,attack=0,pitch=1,velocity=0,tail=0,fade=1;
 float bounce=1,excite=1,mode1[3]{},mode2[3]{};
 bool active=false;mpc::dsp::WhiteNoise noise{0x726531u};mpc::dsp::OnePoleLP low;mpc::dsp::OnePoleHP high;
 void start(const Patch&patch,float v,float sr){p=patch;active=true;velocity=v;amp=1;attack=0;pitch=1;tail=0;fade=1;bounce=excite=1;for(int i=0;i<3;++i)mode1[i]=mode2[i]=0;
 for(int n=0;n<6;++n){phase[n]=p.phase[n];env[n]=last[n]=lastFeedback[n]=0;}low.reset();low.setCoeff(p.cutoff);high.reset();high.setCutoff((p.role==2||p.role==3||p.role==4||p.role==5)?2300:25,sr);}
 void choke(){tail=1;}
 float next(const std::array<float,2049>&table){
  using namespace mpc::dsp;if(!active)return 0;
  float outputs[6]{};float sum=0,norm=0;
  for(int n=5;n>=0;--n){if(!p.enabled[n])continue;
   if(tail>0)env[n]*=p.rel[n];else if(env[n]<1&&last[n]==0){env[n]=std::min(1.f,env[n]+p.atk[n]);if(env[n]>=1)last[n]=1;}else env[n]*=p.dec[n];
   float mod=0;for(unsigned mask=edges[p.algorithm][n];mask;mask&=mask-1)mod+=outputs[__builtin_ctz(mask)];
   float ph=phase[n]+mod*p.index+lastFeedback[n]*p.feedback;ph-=int(ph);if(ph<0)ph+=1;
   float pos=ph*2048;int idx=int(pos);float sine=table[idx]+(table[idx+1]-table[idx])*(pos-idx);
   float osc=sine;switch(p.wave[n]){case 1:osc=sine*(.6f+.4f*sine*sine);break;case 2:osc=1-4*std::fabs(ph-.5f);break;case 3:osc=2*ph-1;break;}
   float out=osc*env[n]*p.lev[n]*(1-p.vel[n]+p.vel[n]*velocity);outputs[n]=out;lastFeedback[n]=out;
   float pitchFactor=std::max(.2f,1+p.bend*pitch-(p.material==1?p.rebound*4*bounce*(1-bounce):0));
   phase[n]+=std::min(.45f,p.inc[n]*pitchFactor);if(phase[n]>=1)phase[n]-=1;
   if(carriers[p.algorithm]&(1u<<n)){sum+=out;norm+=p.lev[n];}
  }
  attack=std::min(1.f,attack+p.attack);amp*=p.ampDecay;pitch*=p.pitchDecay;
  if(tail>0)fade*=.98f;
  if(amp*fade<.0001f)active=false;
  float body=sum/std::max(1.f,norm);
  if(p.material==1){bounce*=p.bounceDecay;body=softClip(body*1.6f)*.8f;}
  if(p.material==2){float ringing=0;for(int i=0;i<3;++i){float y=body*excite*p.modeGain[i]+p.modeA[i]*mode1[i]+p.modeB[i]*mode2[i];mode2[i]=mode1[i];mode1[i]=y;ringing+=y;}excite*=p.exciteDecay;body=body*.6f+ringing*.4f;}
  float noisy=noise.process()*p.noise*(p.role==0?.08f:.65f);
  float x=(body+noisy)*attack*amp*fade*velocity;
  x=high.process(low.process(x));return softClip(x*p.drive)/(1+(p.drive-1)*.35f);
 }
 float lastFeedback[6]{};
};
}
