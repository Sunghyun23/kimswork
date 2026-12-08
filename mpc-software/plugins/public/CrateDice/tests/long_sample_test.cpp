#include "../src/Project.h"
#include <iostream>
int main(int argc,char**argv){using namespace crate;auto root=fs::temp_directory_path()/("crate-long-"+std::to_string(std::random_device{}()));fs::create_directories(root);int checks=0;auto check=[&](bool x,const char*s){if(!x)throw std::runtime_error(s);++checks;};try{
 dsp::WavData w;w.sampleRate=44100;w.channels.assign(2,std::vector<float>(size_t(49*44100),.05f));auto file=root/"texture_17.wav";pcm24(file,w,16000);w={};auto loaded=boundedWav(file);check(loaded.numFrames()==49*44100&&loaded.numChannels()==2,"49-second stereo one-shot loads");loaded={};
 bool rejected=false;try{boundedWav(file,1024);}catch(const std::exception&e){rejected=std::string(e.what()).find("memory")!=std::string::npos;}check(rejected,"decoded budget rejects before allocation");
 auto k=emptyKit();k.name="Long Texture";k.pads[0].sample=file;k.pads[0].role=Role::Perc;auto xpm=exportXpm(k,root/"xpm");check(fs::exists(xpm),"long source exports XPM");
 auto pattern=std::make_unique<PerformancePattern>();pattern->bars=1;pattern->count=1;pattern->hits[0].lane=0;pattern->hits[0].beat=0;pattern->hits[0].velocity=.7f;
 auto project=exportProject(k,*pattern,100,root/"project",-6,argc>1?argv[1]:"Content/Project/blank.json");check(fs::exists(project),"long source exports native project");
 auto bad=root/"bad.wav";{std::ofstream f(bad);f<<"not wav";}rejected=false;try{boundedWav(bad);}catch(const std::exception&){rejected=true;}check(rejected,"invalid file rejected");
 std::cout<<checks<<" long-sample load/memory/XPM/project checks passed\n";fs::remove_all(root);return 0;
 }catch(const std::exception&e){std::cerr<<e.what()<<'\n';fs::remove_all(root);return 1;}}
