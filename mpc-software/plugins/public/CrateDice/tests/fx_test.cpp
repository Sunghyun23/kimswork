#include "../src/Fx.h"
#include <iostream>
#include <stdexcept>
int main(){try{int checks=0;auto check=[&](bool v,const char*s){if(!v)throw std::runtime_error(s);++checks;};
 for(double sr:{8000.,44100.,48000.,96000.,192000.}){
  auto fx=std::make_unique<crate::FxRack>();fx->prepare(sr);std::array<crate::PadFx,16>pads;std::array<float,16>peaks;peaks.fill(.25f);crate::MixFx mix;mix.output=0;fx->begin(pads,peaks,mix);
  float sendL=0,sendR=0,l=.25,r=-.125;fx->pad(0,l,r,sendL,sendR);fx->master(l,r,sendL,sendR);check(std::abs(l-.25f)<1.e-6&&std::abs(r+.125f)<1.e-6,"zero controls give transparent dry signal");
  fx->reset();pads[0].normalize=true;pads[0].pan=-100;fx->begin(pads,peaks,mix);l=.25;r=.25;sendL=sendR=0;fx->pad(0,l,r,sendL,sendR);fx->master(l,r,sendL,sendR);check(std::abs(l-.70794578f)<1.e-5&&r==0,"normalize targets -3dB source peak and hard-left pan mutes right");
  check(crate::normalGain(0)==1&&crate::normalGain(1.e-8f)==1&&crate::normalGain(1.e-5f)<=32,"silence and tiny signals never get unbounded gain");
  fx->reset();pads[0]={};pads[0].distortion=75;fx->begin(pads,peaks,mix);
  l=.25f;r=-.125f;sendL=sendR=0;fx->pad(0,l,r,sendL,sendR);check(std::abs(l-.25f)>.01f,"pad distortion changes selected lane");
  l=.25f;r=-.125f;sendL=sendR=0;fx->pad(1,l,r,sendL,sendR);check(std::abs(l-.25f)<1.e-6&&std::abs(r+.125f)<1.e-6,"other lane stays transparent");
  pads[0].distortion=0;fx->begin(pads,peaks,mix);float previous=0;for(int n=0;n<int(sr*.1);++n){l=.25f;r=-.125f;sendL=sendR=0;fx->pad(0,l,r,sendL,sendR);check(std::isfinite(l)&&std::isfinite(r),"pad distortion smooth finite bypass transition");if(n)check(std::abs(l-previous)<.01f,"no hard distortion switch discontinuity");previous=l;}check(std::abs(l-.25f)<1.e-4,"pad distortion settles to bypass");
  fx->reset();pads[0].distortion=100;mix.compress=100;mix.distortion=100;mix.dust=100;mix.room=100;mix.clipper=100;fx->begin(pads,peaks,mix);double late=0;float max=0;
  for(int n=0;n<int(sr*.6);++n){l=n<100?.9f:0;r=l;sendL=sendR=0;fx->pad(0,l,r,sendL,sendR);fx->master(l,r,sendL,sendR);check(std::isfinite(l)&&std::isfinite(r),"all effects finite at every rate");max=std::max(max,std::max(std::abs(l),std::abs(r)));if(n>int(sr*.04))late+=l*l+r*r;}
  check(max<.251f,"full clipper bounds master signal below its threshold");check(late>1.e-7,"room creates a diffuse tail, not just dry gain");
  fx->reset();fx->begin(pads,peaks,mix);for(int n=0;n<500;++n){l=r=sendL=sendR=0;fx->pad(0,l,r,sendL,sendR);fx->master(l,r,sendL,sendR);check(l==0&&r==0,"enabled FX do not synthesize noise from silence after reset");}
 }
 // A strongly low-passed alternating signal must lose high-frequency energy.
 auto fx=std::make_unique<crate::FxRack>();fx->prepare(44100);std::array<crate::PadFx,16>pads;std::array<float,16>peaks{};crate::MixFx mix;mix.output=0;pads[0].filter=100;fx->begin(pads,peaks,mix);double energy=0;for(int n=0;n<4096;++n){float l=n%2?1:-1,r=l,sl=0,sr=0;fx->pad(0,l,r,sl,sr);energy+=l*l;}check(energy/4096<.005,"pad lowpass attenuates high frequency");
 std::cout<<checks<<" FX finite/bypass/normalize/pan/filter/reverb/clipper assertions passed\n";return 0;
}catch(const std::exception&e){std::cerr<<e.what()<<'\n';return 1;}}
