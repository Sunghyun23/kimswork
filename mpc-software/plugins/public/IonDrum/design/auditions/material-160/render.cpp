// Own audition score. Uses the actual plugin process(), not replacement samples.
#define ION_TEST
#include "../../../src/IONDRUM.cpp"
#include <fstream>
#include <iostream>
struct Note {double beat;int pad,vel;};
int main(int argc,char**argv){if(argc!=2)return 1;std::filesystem::path dir=argv[1];std::filesystem::create_directories(dir);
 auto p=std::make_unique<IONDRUM>();p->set(IONDRUM::Master,-6);std::array<ion::Raw,16>kit;for(int n=0;n<16;++n)kit[n]=ion::initial(n);
 auto source=[&](int pad,const std::array<float,6>&ratio,const std::array<float,6>&level,const std::array<float,6>&decay){auto&r=kit[pad];for(int n=0;n<6;++n){r[ion::op(n,ion::Enabled)]=level[n]>0;r[ion::op(n,ion::Ratio)]=ratio[n];r[ion::op(n,ion::OpLevel)]=level[n];r[ion::op(n,ion::OpDecay)]=decay[n];r[ion::op(n,ion::OpAttack)]=.15f;r[ion::op(n,ion::Velocity)]=55;}};
 auto&r=kit[0];r[ion::Pitch]=-2;r[ion::Tone]=30;r[ion::Feedback]=10;r[ion::Shape]=58;r[ion::Metal]=3;r[ion::Noise]=0;r[ion::Bend]=16;r[ion::Punch]=84;r[ion::Decay]=280;r[ion::Attack]=.25f;r[ion::Drive]=17;r[ion::Filter]=8500;r[ion::Level]=-3;r[ion::Send]=0;r[30]=0;p->set(IONDRUM::MaterialBase,1);
 source(0,{1,1,1,1,1,1},{90,32,0,0,0,0},{280,28,100,100,100,100});
 auto&s=kit[1];s[30]=3;s[ion::Pitch]=2;s[ion::Tone]=58;s[ion::Shape]=12;s[ion::Metal]=18;s[ion::Feedback]=8;s[ion::Noise]=72;s[ion::Drive]=40;s[ion::Filter]=16000;s[ion::Decay]=120;s[ion::Punch]=75;s[ion::Bend]=2;s[ion::Level]=-5;s[ion::Send]=4;
 source(1,{1,1.73f,2.6f,2.71f,1,1},{90,58,36,25,0,0},{120,20,65,15,40,40});
 auto&h=kit[4];h[30]=3;h[ion::Tone]=65;h[ion::Shape]=12;h[ion::Metal]=50;h[ion::Feedback]=14;h[ion::Noise]=34;h[ion::Drive]=22;h[ion::Decay]=35;h[ion::Attack]=.1f;h[ion::Level]=-20;h[ion::Send]=0;
 source(4,{1,1.414f,2.71f,3.13f,5.07f,7.19f},{65,78,50,75,35,65},{35,12,28,15,24,12});
 auto&u=kit[8];u[30]=0;u[ion::Pitch]=-12;u[ion::Tone]=42;u[ion::Shape]=40;u[ion::Metal]=3;u[ion::Feedback]=12;u[ion::Noise]=0;u[ion::Bend]=19;u[ion::Punch]=72;u[ion::Decay]=160;u[ion::Drive]=18;u[ion::Level]=-9;u[ion::Pan]=-20;u[ion::Send]=3;p->set(IONDRUM::MaterialBase+8,1);
 source(8,{1,.5f,1,1,1,1},{85,48,0,0,0,0},{160,32,40,40,40,40});
 auto&m=kit[12];m[30]=3;m[ion::Pitch]=3;m[ion::Tone]=72;m[ion::Metal]=82;m[ion::Shape]=34;m[ion::Feedback]=28;m[ion::Bend]=3;m[ion::Decay]=145;m[ion::Noise]=0;m[ion::Drive]=24;m[ion::Level]=-10;m[ion::Pan]=28;m[ion::Send]=12;p->set(IONDRUM::MaterialBase+12,2);
 source(12,{.5f,2.71f,1.414f,5.07f,3.13f,7.19f},{85,72,63,75,58,65},{145,20,85,14,45,12});
 auto&v=kit[9];v[30]=4;v[ion::Pitch]=-8;v[ion::Tone]=85;v[ion::Metal]=95;v[ion::Shape]=50;v[ion::Feedback]=24;v[ion::Bend]=0;v[ion::Decay]=90;v[ion::Noise]=0;v[ion::Drive]=45;v[ion::Level]=-13;v[ion::Pan]=-32;v[ion::Send]=8;p->set(IONDRUM::MaterialBase+9,2);
 source(9,{.5f,1.618f,2.71f,3.13f,5.07f,7.19f},{85,68,62,60,54,57},{90,22,18,14,12,10});
 auto&b=kit[13];b[30]=0;b[ion::Pitch]=7;b[ion::Tone]=48;b[ion::Feedback]=8;b[ion::Metal]=65;b[ion::Bend]=0;b[ion::Decay]=270;b[ion::Drive]=12;b[ion::Noise]=0;b[ion::Level]=-18;b[ion::Pan]=42;b[ion::Send]=10;p->set(IONDRUM::MaterialBase+13,2);
 source(13,{1,1.618f,3,5.07f,.5f,2.71f},{70,62,45,50,35,42},{270,28,180,25,90,15});
 for(int pad=0;pad<16;++pad)for(int f=0;f<ion::Stride;++f)p->set(IONDRUM::at(pad,f),kit[pad][f]);
 p->prepare(44100,128);
 std::vector<Note>phrase;
 auto add=[&](int pad,int vel,std::initializer_list<double>beats){int n=0;for(double beat:beats)phrase.push_back({beat,pad,std::clamp(vel-(n++%3)*6,1,127)});};
 add(0,122,{0,1.75,3.25,4,5.5,8,9.75,11.5,12,12.75,15.5});add(1,113,{2,6,10,14});add(1,35,{13.875});
 for(int n=0;n<32;++n){if(n==3||n==7||n==13||n==19||n==23||n==27||n==31)continue;phrase.push_back({n*.5,4,n%4==0?70:(n%2==0?55:38)});}add(4,42,{3.75,7.75,11.75,15.625});
 add(12,101,{.75,1.125,4.75,5.125,8.75,9.25,12.5,13.25,14.75,15.125});add(9,85,{3,7.25,11,15.25});add(8,100,{1.375,5.375,9.375,13.375});add(13,80,{7.5,15});add(12,55,{15.5,15.75});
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
 ion::pcm24(dir/"ion-material-half-160.wav",audio);
 std::cout<<"160 BPM halftime, 4-bar phrase twice, "<<phrase.size()<<" notes per phrase, peak before gain "<<peak<<", normalization "<<gain<<"\n";
}
