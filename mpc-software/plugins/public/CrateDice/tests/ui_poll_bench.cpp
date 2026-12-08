#include "mpc_vst2_abi.h"
#include <dlfcn.h>
#include <chrono>
#include <iostream>
static VstIntPtr host(AEffect*,VstInt32 op,VstInt32,VstIntPtr,void*,float){return op==audioMasterVersion?2400:0;}
int main(int argc,char**argv){if(argc!=2)return 2;auto h=dlopen(argv[1],RTLD_NOW);if(!h){std::cerr<<dlerror();return 2;}auto make=(AEffect*(*)(audioMasterCallback))dlsym(h,"VSTPluginMain");auto e=make(host);if(!e)return 2;e->dispatcher(e,effOpen,0,0,nullptr,0);e->dispatcher(e,effIdle_Deprecated,0,0,nullptr,0);volatile float sum=0;auto start=std::chrono::steady_clock::now();for(int k=0;k<100;++k)for(int i=0;i<e->numParams;++i)sum+=e->getParameter(e,i);auto ms=std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-start).count();std::cout<<"{\"reads\":"<<100*e->numParams<<",\"milliseconds\":"<<ms<<"}\n";e->dispatcher(e,effClose,0,0,nullptr,0);dlclose(h);}
