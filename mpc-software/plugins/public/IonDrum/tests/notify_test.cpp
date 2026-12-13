#define ION_TEST
#include "../src/IONDRUM.cpp"
#include <cassert>
#include <iostream>
static std::array<std::atomic<int>,IONDRUM::Total>notified{};
static std::atomic<int>displays{0};
static VstIntPtr host(AEffect*,VstInt32 op,VstInt32 index,VstIntPtr,void*,float){if(op==audioMasterVersion)return 2400;if(op==audioMasterAutomate&&index>=0&&index<IONDRUM::Total)++notified[index];if(op==audioMasterUpdateDisplay)++displays;return 0;}
int main(){auto*p=new IONDRUM;auto*e=mpc::detail::createEffect(p,host);e->dispatcher=ionDispatch;p->startWorker();
 p->set(IONDRUM::Selected,5);p->set(IONDRUM::at(0,28),1);p->set(IONDRUM::Unlock,1);
 for(int i=0;i<100&&notified[IONDRUM::at(0,28)].load()==0;++i)std::this_thread::sleep_for(std::chrono::milliseconds(2));
 assert(notified[IONDRUM::Selected]>0);for(int pad=0;pad<16;++pad)assert(notified[IONDRUM::at(pad,28)]>0);
 for(int i=0;i<100&&p->getBool(IONDRUM::at(0,28));++i)std::this_thread::sleep_for(std::chrono::milliseconds(2));assert(!p->getBool(IONDRUM::at(0,28)));
 p->set(IONDRUM::Next,1);for(int i=0;i<100&&displays.load()==0;++i)std::this_thread::sleep_for(std::chrono::milliseconds(2));assert(displays>0);assert(p->currentProgram()==1);
 // Saved command values must not replay Dice after loading.
 auto saved=p->internalSaveState();ionDispatch(e,effSetChunk,0,VstIntPtr(saved.size()),saved.data(),0);std::this_thread::sleep_for(std::chrono::milliseconds(15));assert(saved==p->internalSaveState());
 ionDispatch(e,effClose,0,0,nullptr,0);std::cout<<"PASS host selected/macro readback, all16 lock notifications, preset header refresh, no state command replay\n";
}
