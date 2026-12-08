#include "../src/Project.h"
#include <iostream>
using namespace crate;
int main(){auto root=fs::temp_directory_path()/("crate-project-"+std::to_string(std::random_device{}()));fs::create_directories(root);int count=0;
 auto check=[&](bool b,const char*m){if(!b)throw std::runtime_error(m);++count;};
 try{
  dsp::WavData wav;wav.sampleRate=44100;wav.channels.resize(1);wav.channels[0].resize(1024,.2f);auto input=root/"input.wav";pcm24(input,wav,1000);auto kit=emptyKit();kit.name="QA & Beat";kit.pads[0].sample=input;kit.pads[1].sample=input;kit.pads[1].tune=-3;kit.pads[1].distortion=90;kit.pads[1].distortionMode=2;
  auto pattern=std::make_unique<PerformancePattern>();pattern->bars=3;pattern->hits[0]={0.,0,.8f};pattern->hits[1]={1.23,1,.4f};pattern->hits[2]={11.99,0,.9f};pattern->count=3;
  const auto schema=fs::path(__FILE__).parent_path().parent_path()/"Content/Project/blank.json";auto dest=root/"export";auto project=exportProject(kit,*pattern,132,dest,-6,schema);check(fs::exists(project),"XPJ exists");auto data=dest/"QA & Beat_[ProjectData]";check(fs::exists(data/"QA & Beat.xpm"),"XPM exists");check(fs::exists(data/"QA & Beat.mid"),"MIDI exists");
  int wavs=0;for(auto&f:fs::directory_iterator(data))if(f.path().extension()==".wav")++wavs;check(wavs==2,"all sample dependencies included and FX variants distinct");
  std::ifstream in(project,std::ios::binary);std::string text((std::istreambuf_iterator<char>(in)),{});check(uint8_t(text[0])==31&&uint8_t(text[1])==139,"native gzip container");check(text.find(input.string())==std::string::npos,"no absolute source paths");
  bool failed=false;try{exportProject(kit,*pattern,132,dest,-6,schema);}catch(...){failed=true;}check(failed&&fs::exists(project),"existing export never overwritten");
  auto bad=kit;bad.pads[1].sample=root/"missing.wav";failed=false;try{exportProject(bad,*pattern,132,root/"bad",-6,schema);}catch(...){failed=true;}check(failed&&!fs::exists(root/"bad")&&!fs::exists(root/"bad.writing"),"missing sample rolls back entire project");
  for(int bars:{1,2,3,4,12}){pattern->bars=bars;pattern->count=1;pattern->hits[0]={bars*4.-.01,15,.3f};exportProject(kit,*pattern,64,root/std::to_string(bars),-6,schema);check(fs::file_size(root/std::to_string(bars)/"QA & Beat.xpj")>100,"bar lengths exported");}
  pattern->count=0;failed=false;try{exportProject(kit,*pattern,132,root/"empty",-6,schema);}catch(...){failed=true;}check(failed&&!fs::exists(root/"empty.writing"),"empty pattern rejected");
  const char* keep=std::getenv("CRATE_PROJECT_FIXTURE");if(keep)fs::copy(root,keep,fs::copy_options::recursive);
  std::cout<<count<<" project export/portable/atomic/failure checks passed\n";fs::remove_all(root);return 0;
 }catch(const std::exception&e){std::cerr<<e.what()<<'\n';fs::remove_all(root);return 1;}
}
