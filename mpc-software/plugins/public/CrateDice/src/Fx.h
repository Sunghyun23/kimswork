// Original lightweight drum mix effects. MIT. Shared live/offline signal path.
#pragma once
#include <array>
#include <algorithm>
#include <cmath>
#include <memory>
#include <cstdint>
namespace crate {
inline float normalGain(float peak){return peak>1.e-6f?std::min(32.f,.70794578f/peak):1.f;}
inline float padDistort(float x,float amount){
 if(amount<=0)return x;const float drive=1+amount*9,makeup=1/(1+amount*2);float z=std::clamp(x*drive,-3.f,3.f);return x+amount*(z*(27.f+z*z)/(27.f+9.f*z*z)*makeup-x);
}
// Four interpolated substeps soften aliasing in the new nonlinear paths.
// SOFT stays sample-for-sample compatible. No transcendental calls in the per-sample shaping loop.
struct DistortionStage {
 float hardDrive=1,hardTarget=1,hardWeight=0,hardWeightTarget=0,foldWeight=0,foldWeightTarget=0;
 float previousL=0,previousR=0;
 void reset(){previousL=previousR=0;}
 void settle(){hardDrive=hardTarget;hardWeight=hardWeightTarget;foldWeight=foldWeightTarget;}
 void begin(float amount,int mode,bool immediate){hardTarget=std::pow(10.f,std::clamp(amount,0.f,1.f)*1.8f);hardWeightTarget=mode==1?1.f:0.f;foldWeightTarget=mode==2?1.f:0.f;if(immediate)settle();}
 void process(float&l,float&r,float amount,float alpha){
  hardDrive+=(hardTarget-hardDrive)*alpha;hardWeight+=(hardWeightTarget-hardWeight)*alpha;foldWeight+=(foldWeightTarget-foldWeight)*alpha;
  auto channel=[&](float x,float&previous){float base=padDistort(x,amount),y=base;
   if(amount>0&&(hardWeight>1.e-7f||foldWeight>1.e-7f)){float hard=0,fold=0;
    for(int i=1;i<=4;++i){float v=previous+(x-previous)*(i*.25f);if(hardWeight>1.e-7f)hard+=std::clamp(v*hardDrive,-1.f,1.f);
     if(foldWeight>1.e-7f){float z=v*(1+amount*15),phase=(z+1)-4*std::floor((z+1)/4);fold+=1-std::abs(phase-2);}}
    y+=hardWeight*(x+amount*(hard*.105f-x)-base)+foldWeight*(x+amount*(fold*.105f-x)-base);
   }previous=x;return y;};l=channel(l,previousL);r=channel(r,previousR);
 }
};
inline float padFilterCoefficient(float amount,double rate){float cutoff=20000.f*std::pow(.009f,std::clamp(amount,0.f,100.f)*.01f);return amount<=0?1.f:1-std::exp(float(-6.283185307*std::min(double(cutoff),rate*.45)/rate));}
struct PadFx {float pan=0,filter=0,send=100;bool normalize=false;float distortion=0;int distortionMode=0;};
struct MixFx {float compress=0,distortion=0,dust=0,room=0,clipper=0,output=-6;int distortionMode=0;};
class FxRack {
 struct Comb {std::array<float,16384> data{};std::array<uint32_t,16384> stamp{};uint32_t epoch=1;int length=1,pos=0;float damp=0;void clear(){pos=0;damp=0;if(++epoch==0){stamp.fill(0);epoch=1;}}float tick(float in,float feedback){float y=stamp[size_t(pos)]==epoch?data[size_t(pos)]:0;damp+=.32f*(y-damp);data[size_t(pos)]=in+damp*feedback;stamp[size_t(pos)]=epoch;if(++pos==length)pos=0;return y;}};
 struct Room {std::array<Comb,8> comb;};
 struct Smooth {float value=0,target=0;float tick(float a){value+=(target-value)*a;return value;}void set(float x,bool immediate){target=x;if(immediate)value=x;}};
 struct Lane {Smooth left,right,filter,send,normal,distortion;float l=0,r=0;DistortionStage shape;};
 std::array<Lane,16> lanes{};DistortionStage masterShape;Smooth comp,dist,dust,wet,clip,output;
 std::unique_ptr<Room> room=std::make_unique<Room>();double sampleRate=44100;float alpha=.002f,env=0,attack=0,release=0,heldL=0,heldR=0;int hold=0;uint32_t noise=0x795ac3u;bool fresh=true,roomActive=false;
 static float saturate(float x){x=std::clamp(x,-3.f,3.f);return x*(27.f+x*x)/(27.f+9.f*x*x);}
public:
 void prepare(double rate){sampleRate=std::clamp(rate,8000.,192000.);alpha=1-std::exp(float(-1/(.008*sampleRate)));attack=1-std::exp(float(-1/(.005*sampleRate)));release=1-std::exp(float(-1/(.1*sampleRate)));const double times[]={.0297,.0371,.0411,.0437,.0308,.0383,.0424,.0451};for(int i=0;i<8;++i)room->comb[i].length=std::min(16384,int(sampleRate*times[i]));reset();}
 void reset(){for(auto&l:lanes){l.l=0;l.r=0;l.shape.reset();}for(auto&c:room->comb)c.clear();masterShape.reset();roomActive=false;env=heldL=heldR=0;hold=0;noise=0x795ac3u;fresh=true;}
 void begin(const std::array<PadFx,16>&settings,const std::array<float,16>&peaks,const MixFx&fx){
  for(int i=0;i<16;++i){const auto&p=settings[i];auto&l=lanes[i];float pan=std::clamp(p.pan,-100.f,100.f)*.01f,g=p.normalize?normalGain(peaks[i]):1.f;l.normal.set(g,fresh);l.distortion.set(std::clamp(p.distortion,0.f,100.f)*.01f,fresh);l.shape.begin(l.distortion.target,p.distortionMode,fresh);l.left.set(pan>0?1-pan:1,fresh);l.right.set(pan<0?1+pan:1,fresh);l.filter.set(padFilterCoefficient(p.filter,sampleRate),fresh);l.send.set(std::clamp(p.send,0.f,100.f)*.01f,fresh);}
  comp.set(std::clamp(fx.compress,0.f,100.f)*.01f,fresh);dist.set(std::clamp(fx.distortion,0.f,100.f)*.01f,fresh);dust.set(std::clamp(fx.dust,0.f,100.f)*.01f,fresh);wet.set(std::clamp(fx.room,0.f,100.f)*.0028f,fresh);clip.set(std::clamp(fx.clipper,0.f,100.f)*.01f,fresh);output.set(std::pow(10.f,fx.output/20.f),fresh);masterShape.begin(dist.target,fx.distortionMode,fresh);fresh=false;
 }
 void pad(int i,float&l,float&r,float&sendL,float&sendR,float gate=1){auto&f=lanes[size_t(i)];if(l==0&&r==0&&f.l==0&&f.r==0){f.left.value=f.left.target;f.right.value=f.right.target;f.filter.value=f.filter.target;f.send.value=f.send.target;f.normal.value=f.normal.target;f.distortion.value=f.distortion.target;f.shape.settle();f.shape.reset();return;}float a=f.filter.tick(alpha);f.l+=a*(l-f.l);f.r+=a*(r-f.r);if(std::abs(f.l)<1.e-20f)f.l=0;if(std::abs(f.r)<1.e-20f)f.r=0;float normal=f.normal.tick(alpha),d=f.distortion.tick(alpha);l=f.l*normal;r=f.r*normal;f.shape.process(l,r,d,alpha);l*=f.left.tick(alpha);r*=f.right.tick(alpha);l*=gate;r*=gate;float s=f.send.tick(alpha);sendL+=l*s;sendR+=r*s;}
 void master(float&l,float&r,float sendL,float sendR){
  float c=comp.tick(alpha),d=dist.tick(alpha),u=dust.tick(alpha),w=wet.tick(alpha),k=clip.tick(alpha),gain=output.tick(alpha);float peak=std::max(std::abs(l),std::abs(r));env+=(peak-env)*(peak>env?attack:release);float cg=1/(1+c*8*std::max(0.f,env-.1f));l*=cg;r*=cg;
  masterShape.process(l,r,d,alpha);
  if(u>0){if(hold--<=0){hold=int(u*9);float steps=32768.f/(1+u*63);noise^=noise<<13;noise^=noise>>17;noise^=noise<<5;float n=(float(noise&65535)/32767.5f-1)*env*.004f*u;heldL=std::round((l+n)*steps)/steps;heldR=std::round((r-n)*steps)/steps;}l+=u*(heldL-l);r+=u*(heldR-r);}
  if(w>1.e-7f){roomActive=true;float rl=0,rr=0;for(int i=0;i<4;++i){rl+=room->comb[i].tick(sendL*.18f,.71f);rr+=room->comb[i+4].tick(sendR*.18f,.73f);}l+=rl*w;r+=rr*w;}else if(roomActive){for(auto&c:room->comb)c.clear();roomActive=false;}
  if(k>0){float threshold=1-.75f*k;auto cut=[&](float x){float a=std::abs(x),knee=threshold*.8f;if(a<=knee)return x;float over=(a-knee)/(threshold-knee);return std::copysign(knee+(threshold-knee)*over/(1+over),x);};l+=k*(cut(l)-l);r+=k*(cut(r)-r);}
  l=std::clamp(l*gain,-1.f,1.f);r=std::clamp(r*gain,-1.f,1.f);
 }
};
}
