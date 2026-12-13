// Original ION DRUM offline renderer / native MPC drum exporter, MIT.
// XPM vocabulary follows the repository's device-tested Crate Dice exporter.
// All allocation, rendering and filesystem operations are worker-only.
#pragma once
#include "FMEngine.h"
#include "Pattern.h"
#include <filesystem>
#include <cstring>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <functional>
#include <stdexcept>
#include <vector>
namespace ion {
namespace fs=std::filesystem;
struct ExportBank {std::array<Raw,16> pads;float master=-6;int selected=0;std::array<int,16>materials{};PatternData pattern;float swing=0,bpm=130;};
struct Rendered {std::vector<float>left,right;};
inline std::string safeName(std::string s){for(char&c:s)if((unsigned char)c<32||std::string("/\\:*?\"<>|").find(c)!=std::string::npos)c='_';while(!s.empty()&&(s.back()=='.'||s.back()==' '))s.pop_back();if(s.empty()||s=="."||s=="..")s="ION Kit";if(s.size()>64)s.resize(64);return s;}
inline std::string xmlText(const std::string&s){std::string r;for(char c:s){if(c=='&')r+="&amp;";else if(c=='<')r+="&lt;";else if(c=='>')r+="&gt;";else if(c=='\"')r+="&quot;";else r+=c;}return r;}
inline fs::path unusedPath(const fs::path&parent,const std::string&name,const std::string&ext=""){for(int n=0;n<10000;++n){auto p=parent/(safeName(name)+(n?" "+std::to_string(n+1):"")+ext);if(!fs::exists(p)&&!fs::exists(p.string()+".writing"))return p;}throw std::runtime_error("Choose another name");}
inline Rendered renderPad(const Raw&raw,int velocity,float master,bool fullFx,int material=0){
 for(float value:raw)if(!std::isfinite(value))throw std::runtime_error("Invalid sound setting");
 if(raw[29]<0||raw[29]>12||raw[30]<0||raw[30]>7)throw std::runtime_error("Invalid role or algorithm");
 for(int field:{Tone,Shape,Feedback,Metal,Noise,Drive,Punch})if(raw[field]<0||raw[field]>100)throw std::runtime_error("Invalid macro setting");
 for(int n=0;n<6;++n)if(raw[op(n,Phase)]<0||raw[op(n,Phase)]>360||raw[op(n,OpLevel)]<0||raw[op(n,OpLevel)]>100)throw std::runtime_error("Invalid operator setting");
 constexpr int sr=44100;std::array<float,2049>table{};for(int i=0;i<=2048;++i)table[i]=std::sin(float(i)*mpc::dsp::kTwoPi/2048);
 Voice voice;voice.noise.reseed(0x1a710u);voice.start(compile(raw,sr,material),float(std::clamp(velocity,1,127))/127,sr);
 mpc::dsp::DCBlocker dcL,dcR;dcL.prepare(sr);dcR.prepare(sr);std::array<float,5743>room{};size_t pos=0;
 const float gain=mpc::dsp::dbToGain(master),v=float(std::clamp(velocity,1,127))/127;Rendered out;out.left.reserve(sr*6);if(fullFx)out.right.reserve(sr*6);
 int tail=0;const int maxFrames=sr*8;
 for(int f=0;f<maxFrames;++f){float y=voice.next(table);float l,r;
  if(fullFx){float a=room[pos],b=room[(pos+431)%room.size()];room[pos]=y*voice.p.send*.12f+a*.48f;pos=(pos+1)%room.size();l=mpc::dsp::softClip(dcL.process(y*voice.p.gl+a*.4f)*gain);r=mpc::dsp::softClip(dcR.process(y*voice.p.gr+b*.4f)*gain);}
  else{l=dcL.process(y*.4f/v);r=0;} // native velocity gain supplies v; OP velocity timbre remains baked.
  if(!std::isfinite(l)||!std::isfinite(r))throw std::runtime_error("Non-finite export audio");
  if(std::fabs(l)>1.00001f||std::fabs(r)>1.00001f)throw std::runtime_error("Export peak too high; lower Drive or Noise");
  out.left.push_back(l);if(fullFx)out.right.push_back(r);
  if(!voice.active){if(++tail>(fullFx?sr*2:256))break;}
 }
 // Retain attack time and decay, remove only trailing near-silence; never trim the front.
 size_t end=out.left.size();while(end>128&&std::fabs(out.left[end-1])<.00001f&&(!fullFx||std::fabs(out.right[end-1])<.00001f))--end;
 end=std::min(out.left.size(),end+64);out.left.resize(end);if(fullFx)out.right.resize(end);
 const size_t fade=std::min<size_t>(64,end);for(size_t i=0;i<fade;++i){float g=float(fade-i-1)/float(fade);out.left[end-fade+i]*=g;if(fullFx)out.right[end-fade+i]*=g;}
 return out;
}
inline void pcm24(const fs::path&path,const Rendered&audio){
 std::ofstream o(path,std::ios::binary);if(!o)throw std::runtime_error("Cannot create WAV");int ch=audio.right.empty()?1:2;uint32_t bytes=uint32_t(audio.left.size()*ch*3);
 auto u16=[&](uint16_t x){o.put(char(x));o.put(char(x>>8));};auto u32=[&](uint32_t x){u16(uint16_t(x));u16(uint16_t(x>>16));};
 o.write("RIFF",4);u32(36+bytes+(bytes&1));o.write("WAVEfmt ",8);u32(16);u16(1);u16(uint16_t(ch));u32(44100);u32(44100*ch*3);u16(uint16_t(ch*3));u16(24);o.write("data",4);u32(bytes);
 for(size_t i=0;i<audio.left.size();++i)for(int c=0;c<ch;++c){float f=c?audio.right[i]:audio.left[i];if(!std::isfinite(f)||std::fabs(f)>1.00001f)throw std::runtime_error("Invalid WAV sample");int32_t x=int32_t(std::lround(std::clamp(f,-1.f,1.f)*8388607));o.put(char(x));o.put(char(x>>8));o.put(char(x>>16));}
 if(bytes&1)o.put(0);o.flush();if(!o)throw std::runtime_error("WAV write failed");o.close();if(!o)throw std::runtime_error("WAV close failed");
}
inline std::string identity(int pad,int vel,const Rendered&w){uint64_t hash=14695981039346656037ull;for(float f:w.left){uint32_t bits;std::memcpy(&bits,&f,4);for(int i=0;i<4;++i){hash^=uint8_t(bits>>(8*i));hash*=1099511628211ull;}}std::ostringstream s;s<<"ION_"<<std::setfill('0')<<std::setw(2)<<pad+1<<"_V"<<std::setw(3)<<vel<<'_'<<std::hex<<hash;return s.str();}
inline fs::path exportKit(const ExportBank&bank,const fs::path&parent,const std::string&title,int layers,const std::function<void(int,int)>&progress={}){
 if(layers!=1&&layers!=4)throw std::runtime_error("Choose one or four layers");fs::create_directories(parent);auto dest=unusedPath(parent,title),stage=fs::path(dest.string()+".writing");if(!fs::create_directory(stage))throw std::runtime_error("Export already running");
 try{
  std::array<std::array<std::string,4>,16>names{};std::array<std::array<size_t,4>,16>frames{};
  const int velocities[]={24,56,88,120};
  for(int p=0;p<16;++p)for(int l=0;l<layers;++l){int vel=layers==1?127:velocities[l];auto audio=renderPad(bank.pads[p],vel,bank.master,false,bank.materials[p]);auto name=identity(p,vel,audio);pcm24(stage/(name+".wav"),audio);names[p][l]=name;frames[p][l]=audio.left.size();if(progress)progress(p*layers+l+1,16*layers);}
  const auto name=safeName(title);auto file=stage/(name+".xpm");std::ofstream o(file);if(!o)throw std::runtime_error("Cannot create XPM");auto tag=[&](const char*n,const auto&v){o<<'<'<<n<<'>'<<v<<"</"<<n<<">\n";};
  o<<"<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n<MPCVObject><Version><File_Version>2.1</File_Version><Application>MPC-V</Application><Application_Version>3.10.1</Application_Version><Platform>Linux</Platform></Version><Program type=\"Drum\">\n";
  tag("ProgramName",xmlText(name));tag("Volume",mpc::dsp::dbToGain(bank.master));tag("Pan",.5);tag("Mute","False");tag("Solo","False");tag("Program_Polyphony",0);o<<"<Instruments>\n";
  for(int p=0;p<128;++p){bool active=p<16;Raw r=active?bank.pads[p]:Raw{};o<<"<Instrument number=\""<<p+1<<"\">\n";
   tag("Volume",active?mpc::dsp::dbToGain(r[Level]):1.f);tag("Pan",active?(r[Pan]+100)/200:.5f);tag("Mute","False");tag("Solo","False");tag("FilterType",2);tag("Cutoff",1);tag("Resonance",0);tag("FilterEnvAmt",0);tag("VolumeAttack",0);tag("VolumeDecay",1);tag("VolumeSustain",1);tag("VolumeRelease",0);tag("VolumeADEnvelope","False");tag("VelocitySensitivity",1);tag("TuneCoarse",0);tag("TuneFine",0);tag("Mono","True");tag("Polyphony",1);tag("ZonePlay",1);tag("MuteGroup",active?int(r[Choke]):0);tag("TriggerMode",0);tag("WarpEnable","False");o<<"<Layers>\n";
   for(int l=0;l<4;++l){bool on=active&&l<layers;std::string sample=on?names[p][l]:"";size_t n=on?frames[p][l]:0;o<<"<Layer number=\""<<l+1<<"\">\n";tag("Active",on?"True":"False");tag("Volume",1);tag("Pan",.5);tag("TuneCoarse",0);tag("TuneFine",0);tag("VelStart",layers==4?l*32:0);tag("VelEnd",layers==4?l*32+31:127);tag("RootNote",36+p);tag("KeyTrack","False");tag("SampleName",sample);tag("SampleFile",on?sample+".wav":"");tag("SliceIndex",129);tag("SliceStart",0);tag("SliceEnd",n);tag("SampleStart",0);tag("SampleEnd",n);tag("Direction",0);tag("SliceLoop",0);o<<"</Layer>\n";}
   o<<"</Layers></Instrument>\n";
  }
  o<<"</Instruments><PadNoteMap>\n";for(int p=0;p<128;++p)o<<"<PadNote number=\""<<p+1<<"\"><Note>"<<36+p<<"</Note></PadNote>\n";
  o<<"</PadNoteMap><PadGroupMap>\n";for(int p=0;p<128;++p)o<<"<PadGroup number=\""<<p+1<<"\"><Group>0</Group></PadGroup>\n";o<<"</PadGroupMap></Program></MPCVObject>\n";o.flush();if(!o)throw std::runtime_error("XPM write failed");o.close();if(!o)throw std::runtime_error("XPM close failed");
  std::ofstream readme(stage/"READ ME.txt");readme<<"Load "<<name<<".xpm in MPC. Keep the WAV files beside it.\nA1-A16 match ION DRUM pads1-16. "<<layers<<" velocity layer(s).\nFM synthesis, Pitch, envelopes, noise, Filter and Drive are printed. Level/Pan/Choke and Master are native parameters.\nFM velocity timbre is approximated by the rendered layers; native velocity supplies amplitude. One layer captures the velocity127 timbre.\nSend ambience and host track/master FX are NOT included in XPM. PAD WAV + FX prints the selected pad with internal ambience/master/pan, excluding external MPC effects.\nThis sampled kit does not contain an editable FM engine. Save a native ION DRUM preset to edit the original synthesis later.\n";readme.flush();if(!readme)throw std::runtime_error("Instructions write failed");readme.close();fs::rename(stage,dest);return dest/file.filename();
 }catch(...){std::error_code ec;fs::remove_all(stage,ec);throw;}
}
inline fs::path exportPattern(const ExportBank&bank,const fs::path&parent,const std::string&name,bool ionNotes=false){
 fs::create_directories(parent);auto path=unusedPath(parent,name,".mid"),stage=fs::path(path.string()+".writing");
 try{auto bytes=patternMidi(bank.pattern,bank.swing,bank.bpm,ionNotes?72:36);std::ofstream o(stage,std::ios::binary);if(!o)throw std::runtime_error("Cannot create MIDI");o.write(reinterpret_cast<const char*>(bytes.data()),bytes.size());o.close();if(!o)throw std::runtime_error("MIDI write failed");fs::rename(stage,path);return path;}catch(...){std::error_code ec;fs::remove(stage,ec);throw;}
}
inline fs::path exportPad(const ExportBank&bank,const fs::path&parent,const std::string&name){fs::create_directories(parent);auto path=unusedPath(parent,name,".wav"),stage=fs::path(path.string()+".writing");try{auto a=renderPad(bank.pads[std::clamp(bank.selected,0,15)],127,bank.master,true,bank.materials[std::clamp(bank.selected,0,15)]);pcm24(stage,a);fs::rename(stage,path);return path;}catch(...){std::error_code ec;fs::remove(stage,ec);throw;}}
}
