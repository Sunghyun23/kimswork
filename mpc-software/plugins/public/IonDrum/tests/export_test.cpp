#define ION_TEST
#include "../src/IONDRUM.cpp"
#include "dsp/wav.h"
#include <cassert>
#include <iostream>
int main(int argc,char**argv){assert(argc==2);namespace fs=std::filesystem;auto parent=fs::path(argv[1]);fs::create_directories(parent);
 ion::ExportBank bank;for(int p=0;p<16;++p)bank.pads[p]=ion::initial(p);bank.selected=13;auto original=bank;
 auto xpm=ion::exportKit(bank,parent,"QA & ION",4);assert(fs::exists(xpm));assert(std::memcmp(bank.pads.data(),original.pads.data(),sizeof(bank.pads))==0);
 int wavCount=0;for(auto&f:fs::directory_iterator(xpm.parent_path()))if(f.path().extension()==".wav"){dsp::WavData wav;assert(dsp::loadWav(f.path().string(),wav));assert(wav.numChannels()==1&&wav.sampleRate==44100&&wav.numFrames()>=128);++wavCount;}assert(wavCount==64);
 auto second=ion::exportKit(bank,parent,"QA & ION",1);assert(second.parent_path()!=xpm.parent_path());
 auto one=ion::exportPad(bank,parent,"One Shot");dsp::WavData pad;assert(dsp::loadWav(one.string(),pad));assert(pad.numChannels()==2&&pad.sampleRate==44100);
 // Malformed candidate leaves no committed/partial kit and preserves previous exports.
 bank.pads[0][ion::Tone]=std::numeric_limits<float>::quiet_NaN();bool failed=false;try{ion::exportKit(bank,parent,"Invalid",1);}catch(...){failed=true;}assert(failed&&!fs::exists(parent/"Invalid")&&!fs::exists(parent/"Invalid.writing"));assert(fs::exists(xpm));
 // PAD WAV+FX follows the actual live engine for a deterministic/noise-free hit.
 auto p=std::make_unique<IONDRUM>();p->set(IONDRUM::at(0,ion::Noise),0);p->prepare(44100,256);auto raw=ion::initial(0);raw[ion::Noise]=0;auto rendered=ion::renderPad(raw,127,-6,true);
 for(int block=0;block<32;++block){float l[256]{},r[256]{};float*o[]={l,r};auto note=mpc::MidiEvent::noteOn(0,24,127);mpc::ProcessContext c;c.outputs=o;c.numOutputs=2;c.numFrames=256;c.midi=block==0?&note:nullptr;c.numMidiEvents=block==0?1:0;p->process(c);for(int i=0;i<256;++i){int frame=block*256+i;assert(std::fabs(l[i]-rendered.left[frame])<.000001f);assert(std::fabs(r[i]-rendered.right[frame])<.000001f);}}
 std::cout<<"PASS 64 mono velocity samples, stereo full-FX pad, unique names, rollback, unchanged source and live-render parity\n";
}
