#include "../src/Xpm.h"
#include <iostream>
int main(){using namespace crate;auto root=fs::temp_directory_path()/("crate-xpmfx-"+std::to_string(std::random_device{}()));fs::create_directories(root);try{int checks=0;auto check=[&](bool x,const char*s){if(!x)throw std::runtime_error(s);++checks;};
 for(double rate:{8000.,44100.,96000.,192000.})for(int channels:{1,2})for(int mode:{0,1,2}){
  dsp::WavData src;src.sampleRate=rate;src.channels.resize(channels);for(int c=0;c<channels;++c){src.channels[c].resize(4096);for(int n=0;n<4096;++n)src.channels[c][n]=float((c?-.15:.2)*std::sin(n*.37));}
  auto input=root/"source.wav";pcm24(input,src,16000);auto original=boundedWav(input);auto kit=emptyKit();auto&p=kit.pads[0];p.sample=input;p.decay=800;p.normalize=true;p.filter=72;p.distortion=65;p.level=-6;p.pan=-20;p.tune=3.2;p.distortionMode=mode;
  auto dest=root/("kit"+std::to_string(int(rate))+std::to_string(channels)+std::to_string(mode));auto xpm=exportXpm(kit,dest,-12);auto name=sampleIdentity(original,p,0);auto printed=boundedWav(dest/(name+".wav"));check(printed.numChannels()==channels&&printed.numFrames()==original.numFrames()&&printed.sampleRate==rate,"XPM PCM preserves source format");
  auto rack=std::make_unique<FxRack>();rack->prepare(rate);std::array<PadFx,16>pads{};std::array<float,16>peaks{};for(const auto&ch:original.channels)for(float x:ch)peaks[0]=std::max(peaks[0],std::abs(x));pads[0]={0,p.filter,0,true,p.distortion,p.distortionMode};MixFx master;rack->begin(pads,peaks,master);
  const float level=std::pow(10.f,p.level/20.f);double env=1,decay=std::exp(-6.907755278982137/(p.decay*.001*rate)),error=0,delta=0;
  for(size_t n=0;n<original.numFrames();++n){double edge=std::min(1.,double(n)/32.)*std::min(1.,double(original.numFrames()-n)/64.);float l=float(original.channels[0][n]*env*edge)*level,r=float(original.channels[channels-1][n]*env*edge)*level,sl=0,sr=0;rack->pad(0,l,r,sl,sr);error=std::max(error,double(std::abs(printed.channels[0][n]*level-l)));if(channels==2)error=std::max(error,double(std::abs(printed.channels[1][n]*level-r)));delta+=std::abs(printed.channels[0][n]-original.channels[0][n]);env*=decay;check(std::isfinite(printed.channels[0][n]),"printed samples finite");}
  check(error<2.e-6,"printed FX matches shared live pad chain at full velocity and neutral pitch");check(delta>10,"distortion/filter actually change exported sound");
  std::ifstream xml(xpm);std::string text((std::istreambuf_iterator<char>(xml)),{});check(text.find("<TuneCoarse>3</TuneCoarse>")!=std::string::npos&&text.find("<Pan>0.4</Pan>")!=std::string::npos,"XPM keeps native tune and pan");
  auto different=p;different.distortionMode=(mode+1)%3;check(sampleIdentity(original,different,0)!=name,"mode changes printed sample identity");
  auto changed=p;changed.filter+=1;check(sampleIdentity(original,changed,0)!=name,"filter changes sample identity");changed=p;changed.distortion+=1;check(sampleIdentity(original,changed,0)!=name,"distortion changes sample identity");changed=p;changed.level-=1;check(sampleIdentity(original,changed,0)!=name,"pre-distortion drive level changes sample identity");
 }
 std::cout<<checks<<" XPM printed FX/audio/identity checks passed\n";fs::remove_all(root);return 0;
}catch(const std::exception&e){std::cerr<<e.what()<<'\n';fs::remove_all(root);return 1;}}
