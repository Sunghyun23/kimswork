// The host caches UI values: MIDI changes must arrive without a touch/value read.
#include "../src/CrateDice.cpp"
#include <iostream>
static int idleRequests=0,selectionNotifications=0,displayUpdates=0,automations=0;static float selected=-1;static bool wrongThread=false;static pthread_t uiThread;
static VstIntPtr host(AEffect*,VstInt32 op,VstInt32 index,VstIntPtr,void*,float value){if(op==audioMasterVersion)return 2400;if(op==audioMasterNeedIdle_Deprecated){++idleRequests;return 1;}if(op==audioMasterAutomate){++automations;if(!pthread_equal(pthread_self(),uiThread))wrongThread=true;if(index==65){selected=value;++selectionNotifications;}}if(op==audioMasterUpdateDisplay)++displayUpdates;return 0;}
static void* play(void* pointer){auto*p=static_cast<CrateDice*>(pointer);std::array<float,32>l{},r{};float*out[]={l.data(),r.data()};auto note=mpc::MidiEvent::noteOn(0,26,100);mpc::ProcessContext c;c.outputs=out;c.numOutputs=2;c.numFrames=32;c.sampleRate=44100;c.midi=&note;c.numMidiEvents=1;p->process(c);return nullptr;}
int main(){auto root=crate::fs::temp_directory_path()/("crate-idle-"+std::to_string(std::random_device{}()));crate::fs::create_directories(root);setenv("MPC_PLUGIN_FOLDER",root.c_str(),1);unsetenv("CRATE_DICE_KIT");unsetenv("CRATE_DICE_METADATA");uiThread=pthread_self();auto*effect=VSTPluginMain(host);if(!effect)return 1;auto*p=static_cast<CrateDice*>(effect->object);effect->dispatcher(effect,effOpen,0,0,nullptr,0);effect->dispatcher(effect,effIdle_Deprecated,0,0,nullptr,0);selectionNotifications=displayUpdates=automations=0;
 pthread_t audio;pthread_create(&audio,nullptr,play,p);pthread_join(audio,nullptr);
 // Poll only documented idle; never getParameter/getParamDisplay, never touch UI.
 for(int i=0;i<100&&selected!=1.f/15;++i){std::this_thread::sleep_for(std::chrono::milliseconds(8));effect->dispatcher(effect,effIdle_Deprecated,0,0,nullptr,0);}
 p->beginHostSave();effect->dispatcher(effect,effIdle_Deprecated,0,0,nullptr,0);p->endHostSave();
 bool ok=idleRequests>0&&selectionNotifications>0&&std::abs(selected-1.f/15)<1e-6&&displayUpdates>0&&automations<32&&!wrongThread&&p->getInt(crate::EditorPage)==0;
 effect->dispatcher(effect,effClose,0,0,nullptr,0);crate::fs::remove_all(root);if(!ok){std::cerr<<"Missing idle subscription or UI selection notification\n";return 1;}std::cout<<"MIDI pad2 reached cached host UI through subscribed idle without touch/value polling; callbacks stayed on UI thread; "<<automations<<" value notifications\n";}
