#include "../src/Fx.h"
#include <iostream>
int main(){try{int checks=0;auto ck=[&](bool x,const char*s){if(!x)throw std::runtime_error(s);++checks;};
for(double rate:{8000.,44100.,48000.,96000.,192000.})for(int mode:{0,1,2}){
 auto rack=std::make_unique<crate::FxRack>();rack->prepare(rate);std::array<crate::PadFx,16>p{};std::array<float,16>peaks{};crate::MixFx m;m.output=0;p[0].distortion=100;p[0].distortionMode=mode;m.distortion=100;m.distortionMode=mode;rack->begin(p,peaks,m);
 for(int n=0;n<20000;++n){float l=.35f*std::sin(float(n)*.027f),r=-l,sl=0,sr=0;float other=l,otherR=r;rack->pad(1,other,otherR,sl,sr);ck(std::abs(other-l)<1.e-6f&&std::abs(otherR-r)<1.e-6f,"unaffected pad remains dry");rack->pad(0,l,r,sl,sr);rack->master(l,r,sl,sr);ck(std::isfinite(l)&&std::isfinite(r)&&std::abs(l)<=1&&std::abs(r)<=1,"extreme modes finite and bounded");}
 // Constant-input mode changes should crossfade, not abruptly jump to the new curve.
 rack->reset();p[0].distortion=85;p[0].distortionMode=0;m.distortion=0;rack->begin(p,peaks,m);float prev=0;
 for(int n=0;n<int(rate*.1);++n){float l=.21,r=.21,sl=0,sr=0;rack->pad(0,l,r,sl,sr);prev=l;}
 p[0].distortionMode=mode;rack->begin(p,peaks,m);for(int n=0;n<int(rate*.1);++n){float l=.21,r=.21,sl=0,sr=0;rack->pad(0,l,r,sl,sr);ck(std::abs(l-prev)<.02f,"mode change crossfades smoothly");prev=l;}
}
for(float x:{-2.f,-.7f,-.02f,0.f,.02f,.7f,2.f})for(float amount:{0.f,.2f,.8f,1.f}){crate::DistortionStage s;s.begin(amount,0,true);float l=x,r=-x;s.process(l,r,amount,.01);ck(l==crate::padDistort(x,amount)&&r==crate::padDistort(-x,amount),"SOFT exact legacy transfer");s.begin(0,2,true);s.process(l,r,0,.01);ck(l==crate::padDistort(x,amount),"zero amount bypasses every mode");}
std::cout<<checks<<" distortion mode isolation/transition/legacy/finite checks passed\n";return 0;}catch(const std::exception&e){std::cerr<<e.what()<<'\n';return 1;}}
