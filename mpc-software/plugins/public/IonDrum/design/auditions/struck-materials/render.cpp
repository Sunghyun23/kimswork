// Own audition score. Uses the actual plugin process(), not replacement samples.
#define ION_TEST
#include "../../../src/IONDRUM.cpp"
#include <fstream>
#include <iostream>
struct Note {double beat;int pad,vel;};
int main(int argc,char**argv){if(argc<2||argc>3)return 1;
 const bool fractured=argc==3&&std::string(argv[2])=="fractured";
 if(argc==3&&!fractured)return 1;
 std::filesystem::path dir=argv[1];std::filesystem::create_directories(dir);
 auto p=std::make_unique<IONDRUM>();p->set(IONDRUM::Master,-6);std::array<ion::Raw,16>kit;for(int n=0;n<16;++n)kit[n]=ion::initial(n);
 auto source=[&](int pad,const std::array<float,6>&ratio,const std::array<float,6>&level,const std::array<float,6>&decay){auto&r=kit[pad];for(int n=0;n<6;++n){r[ion::op(n,ion::Enabled)]=level[n]>0;r[ion::op(n,ion::Ratio)]=ratio[n];r[ion::op(n,ion::OpLevel)]=level[n];r[ion::op(n,ion::OpDecay)]=decay[n];r[ion::op(n,ion::OpAttack)]=.15f;r[ion::op(n,ion::Velocity)]=55;}};
 auto&r=kit[0];r[ion::Pitch]=-2;r[ion::Tone]=30;r[ion::Feedback]=10;r[ion::Shape]=58;r[ion::Metal]=3;r[ion::Noise]=0;r[ion::Bend]=16;r[ion::Punch]=84;r[ion::Decay]=280;r[ion::Attack]=.25f;r[ion::Drive]=17;r[ion::Filter]=8500;r[ion::Level]=-3;r[ion::Send]=0;r[30]=0;p->set(IONDRUM::MaterialBase,1);
 source(0,{1,1,1,1,1,1},{90,32,0,0,0,0},{280,28,100,100,100,100});
 auto&s=kit[1];s[30]=3;s[ion::Pitch]=2;s[ion::Tone]=58;s[ion::Shape]=12;s[ion::Metal]=18;s[ion::Feedback]=8;s[ion::Noise]=72;s[ion::Drive]=40;s[ion::Filter]=16000;s[ion::Decay]=120;s[ion::Punch]=75;s[ion::Bend]=2;s[ion::Level]=-5;s[ion::Send]=4;
 source(1,{1,1.73f,2.6f,2.71f,1,1},{90,58,36,25,0,0},{120,20,65,15,40,40});
 auto&h=kit[4];h[30]=3;h[ion::Tone]=65;h[ion::Shape]=12;h[ion::Metal]=50;h[ion::Feedback]=14;h[ion::Noise]=34;h[ion::Drive]=22;h[ion::Decay]=35;h[ion::Attack]=.1f;h[ion::Level]=-20;h[ion::Send]=0;
 source(4,{1,1.414f,2.71f,3.13f,5.07f,7.19f},{65,78,50,75,35,65},{35,12,28,15,24,12});
 // The same five patches available on the factory Glass Room kit.
 for(int pad:{8,9,12,13,14}){
  ion::tuneGlassRoomPercussion(pad,kit[pad]);
  p->set(IONDRUM::MaterialBase+pad,float(ion::glassRoomMaterial(pad)));
 }
 // A second tom uses the Elastic A15 patch on a spare audition pad.
 kit[11]=ion::initial(14);
 ion::tuneGlassRoomPercussion(14,kit[11],true);
 kit[11][ion::Pan]=-9;
 kit[10]=kit[14];
 kit[10][ion::Pitch]+=4;
 kit[10][ion::Pan]=27;
 kit[10][ion::Level]=-7;
 kit[10][ion::Decay]=112;
 kit[10][ion::op(0,ion::OpDecay)]=100;
 kit[10][ion::op(2,ion::OpDecay)]=83;
 p->set(IONDRUM::MaterialBase+11,0);
 if(fractured){
  // The same low figure alternates between a blunt pulse and a shorter growl.
  kit[2]=kit[0];
  kit[2][ion::Pitch]=10;
  kit[2][ion::Bend]=5;
  kit[2][ion::Tone]=54;
  kit[2][ion::Drive]=43;
  kit[2][ion::Decay]=137;
  kit[2][ion::op(1,ion::Ratio)]=1.47f;
  kit[2][ion::op(1,ion::OpLevel)]=45;
  kit[2][ion::op(1,ion::OpDecay)]=79;
  p->set(IONDRUM::MaterialBase+2,1);
  kit[12][ion::Decay]=188;
  kit[12][ion::Send]=0;
 }
 for(int pad=0;pad<16;++pad)for(int f=0;f<ion::Stride;++f)p->set(IONDRUM::at(pad,f),kit[pad][f]);
 p->prepare(44100,128);
 std::vector<Note>phrase;
 auto add=[&](int pad,int vel,std::initializer_list<double>beats){int n=0;for(double beat:beats)phrase.push_back({beat,pad,std::clamp(vel-(n++%3)*6,1,127)});};
 if(fractured){
  // Recurring four-hit cell, with room for isolated replies.
  for(double bar:{0.,4.,8.}){
   add(0,122,{bar,bar+1.125});
   add(2,111,{bar+.75,bar+1.5});
  }
  add(12,120,{1.875,5.875,9.875,10.125});
  add(1,115,{2.25,6,10.5});
  add(9,99,{2.625,2.875,6.625,11.125});
  add(8,113,{3.25,7.125});
  add(4,59,{3.75,10.875});
  add(13,92,{7.5});
  add(14,114,{11.5});
  // Cut the figure short in bar four. Two clangs, one empty beat, deep impact.
  add(0,123,{12});
  add(2,109,{12.75});
  add(10,106,{13,13.5});
  add(11,127,{15});
 }else{
 add(0,122,{0,1.75,3.25,4,5.5,8,9.75,11.5,12,12.75,15.5});
 add(1,113,{2,6,10,14});
 add(4,58,{.5,1.5,2.5,3.5,4.5,5.5,6.5,8.5,9.5,10.5,11.5,12.5,14.5,15.625});
 add(13,115,{.75,3,4.75,7,8.75,11,13,15});
 add(8,119,{1.5,5.375,9.375,12.25,13.625});
 add(9,110,{2.75,5.125,6.875,7.25,10.75,11.25,14.625,15.75});
 add(12,108,{1.125,3.75,6.5,8.25,10.375,12.5,14.875,15.375});
 // Give the tom exposed syncopations and a short fill into the next downbeat.
 add(11,123,{3.375,7.75,11.375});
 add(14,115,{3.625,7.5,11.625});
 // Beat 2 carries two short hits. Beat 3 is empty. The deep hit opens beat 4.
 phrase.erase(std::remove_if(phrase.begin(),phrase.end(),[](const Note& n){
  return n.beat>=13;
 }),phrase.end());
 phrase.push_back({13,10,104});
 phrase.push_back({13.5,10,95});
 phrase.push_back({15,11,127});
 }
 std::vector<Note>notes=phrase;for(auto n:phrase){n.beat+=16;notes.push_back(n);}std::sort(notes.begin(),notes.end(),[](auto&a,auto&b){return a.beat<b.beat;});
 std::ofstream score(dir/"score.csv");score<<"beat,pad,velocity,material\n";for(auto n:phrase)score<<n.beat<<','<<n.pad+1<<','<<n.vel<<','<<p->getInt(IONDRUM::MaterialBase+n.pad)<<'\n';
 auto state=p->internalSaveState();std::ofstream saved(dir/"sound-state.bin",std::ios::binary);saved.write((char*)state.data(),state.size());
 ion::Rendered audio;float l[128]{},rr[128]{};float*out[]={l,rr};mpc::ProcessContext ctx;ctx.outputs=out;ctx.numOutputs=2;ctx.transport.bpm=160;size_t next=0;
 int frames=44100*12;for(int offset=0;offset<frames;offset+=128){ctx.numFrames=std::min(128,frames-offset);mpc::MidiEvent events[32];int count=0;
  while(next<notes.size()){auto n=notes[next];int when=int(std::llround(n.beat*60/160*44100));if(when>=offset+ctx.numFrames)break;if(count>=32)throw std::runtime_error("MIDI capacity");events[count++]=mpc::MidiEvent::noteOn(0,72+n.pad,n.vel,std::max(0,when-offset));++next;}
  ctx.midi=events;ctx.numMidiEvents=count;p->process(ctx);audio.left.insert(audio.left.end(),l,l+ctx.numFrames);audio.right.insert(audio.right.end(),rr,rr+ctx.numFrames);
 }
 float peak=0;double energy=0;for(auto*channel:{&audio.left,&audio.right})for(float x:*channel){if(!std::isfinite(x))throw std::runtime_error("Nonfinite audio");peak=std::max(peak,std::fabs(x));energy+=x*x;}
 if(peak<.001f)throw std::runtime_error("Silent render");float gain=.88f/peak;
 for(auto*channel:{&audio.left,&audio.right})for(size_t n=0;n<channel->size();++n)(*channel)[n]*=gain*std::min(1.f,float(channel->size()-n-1)/220);
 ion::pcm24(dir/(fractured?"ion-fractured-160.wav":"ion-impact-break-160.wav"),audio);
 if(fractured){std::cout<<"Rendered "<<phrase.size()<<" hits per four bars at 160 BPM\n";return 0;}
 // Solo examples in order: Bell, Rubber, Hollow, Metal, Higher Tom, Lower Tom, Kick. Common gain, two velocities each.
 ion::Rendered solo;
 for(int pad:{13,8,9,12,14,11,0})for(int velocity:{70,115}){
  auto hit=ion::renderPad(kit[pad],velocity,-6,true,p->getInt(IONDRUM::MaterialBase+pad));
  for(size_t i=0;i<44100;++i){
   solo.left.push_back(i<hit.left.size()?hit.left[i]:0);
   solo.right.push_back(i<hit.right.size()?hit.right[i]:0);
  }
 }
 float soloPeak=0;
 for(auto*channel:{&solo.left,&solo.right})for(float x:*channel)soloPeak=std::max(soloPeak,std::fabs(x));
 for(auto*channel:{&solo.left,&solo.right})for(float&x:*channel)x*=.87f/soloPeak;
 ion::pcm24(dir/"ion-impact-break-solos.wav",solo);
 std::cout<<"160 BPM halftime, 4-bar phrase twice, "<<phrase.size()<<" notes per phrase, peak before gain "<<peak<<", normalization "<<gain<<"\n";
}
