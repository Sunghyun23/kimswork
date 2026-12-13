// ION DRUM: MIDI -> 6-OP PM + synthesized noise -> filters/drive -> send -> stereo.
// Dice is generated on a worker, never from process(); all storage is bounded.
#include "mpc_plugin.h"
#include "FMEngine.h"
#include "MaterialPresets.h"
#include "ExportControl.h"
#include "Pattern.h"
#include "dsp/smoother.h"
#include <thread>
#include <chrono>
#include <atomic>
#include <array>
#include <mutex>

class IONDRUM:public mpc::Plugin {
public:
 enum {Master=0,Selected=1,SelectedOp=2,Kit=3,MacroBase=4,LockBase=20,OpBase=32,OpLockBase=44,
 Algorithm=56,AlgoLock=57,PadLock=58,Role=59,DicePad=60,DiceKit=61,Undo=62,Unlock=63,Prev=64,Next=65,
 TriggerBase=66,DataBase=82,ExportBase=DataBase+ion::Pads*ion::Stride,PatternBase=ExportBase+ion::ExportControl::Count,
 PLength=PatternBase,PStyle,PSwing,PHumanize,PKick,PSnare,PHat,PPerc,PDivision,PVelocity,PAccent,PBpm,PPreview,PFollow,PRoll,PUndo,PLocks,PSeeds=PLocks+16,PView=PSeeds+16,PControls=PView+1,PActivity=PControls+16,PSelectedRoll=PActivity+16,MaterialEdit=PSelectedRoll+1,MaterialBase=MaterialEdit+1,OpEnabledView=MaterialBase+16,PVelocityVariation=OpEnabledView+6,Total=PVelocityVariation+1};
 static int at(int pad,int field){return DataBase+pad*ion::Stride+field;}
 static mpc::PluginInfo infoFor(){mpc::PluginInfo i;i.name="ION DRUM";i.vendor="kim";i.uniqueId=MPC_FOURCC('K','k','L','U');i.version=304;i.isInstrument=true;i.numInputs=0;i.numOutputs=2;return i;}
 static mpc::Param macro(int f,const std::string&id,const std::string&name){
  using namespace mpc;static const float lo[16]={-24,0,0,0,.1f,20,0,0,0,0,0,300,-36,-100,0,0};
  static const float hi[16]={24,100,100,85,30,3000,100,48,100,100,100,18000,0,100,100,8};
  auto p=floatParam(id.c_str(),name.c_str(),lo[f],hi[f],ion::initial(0)[f],f==0||f==7?"st":(f==4||f==5?"ms":(f==11?"Hz":(f==12?"dB":"%"))),f==0||f==4||f==12?1:0);
  if(f==15)p=intParam(id.c_str(),name.c_str(),0,8,0);return p;}
 static mpc::Param opParam(int f,const std::string&id,const std::string&name){
  using namespace mpc;switch(f){case ion::Enabled:return boolParam(id.c_str(),name.c_str(),true);
   case ion::Mode:return choiceParam(id.c_str(),name.c_str(),{"RATIO","FIXED"});
   case ion::Ratio:return floatParam(id.c_str(),name.c_str(),.125f,16,1,"x",3);
   case ion::Fixed:return floatParam(id.c_str(),name.c_str(),20,16000,220,"Hz",0);
   case ion::Fine:return floatParam(id.c_str(),name.c_str(),-100,100,0,"ct",1);
   case ion::OpLevel:return floatParam(id.c_str(),name.c_str(),0,100,70,"%",0);
   case ion::OpAttack:return floatParam(id.c_str(),name.c_str(),.1f,80,.2f,"ms",1);
   case ion::OpDecay:return floatParam(id.c_str(),name.c_str(),10,3000,350,"ms",0);
   case ion::Release:return floatParam(id.c_str(),name.c_str(),10,1000,80,"ms",0);
   case ion::Wave:return choiceParam(id.c_str(),name.c_str(),{"SINE","SOFT","TRI","SAW"});
   case ion::Velocity:return floatParam(id.c_str(),name.c_str(),0,100,65,"%",0);
   default:return floatParam(id.c_str(),name.c_str(),0,360,0,"deg",0);}}
 IONDRUM():mpc::Plugin(infoFor()){
  using namespace mpc;addParam(floatParam("master","Master",-40,0,-6,"dB",1));
  addParam(intParam("selected_pad","Selected Pad",0,15,0));addParam(intParam("selected_op","Selected OP",0,5,0));
  addParam(choiceParam("kit","Kit",{"DEEP METAL","ELASTIC","GLASS ROOM","INIT"}));
  const char*mn[]={"Pitch","Tone","Shape","Feedback","Attack","Decay","Punch","Bend","Metal","Noise","Drive","Filter","Level","Pan","Send","Choke"};
  const char*on[]={"OP On","Freq Mode","Ratio","Fixed Hz","Fine","OP Level","OP Attack","OP Decay","Release","Wave","Velocity","Phase"};
  for(int f=0;f<16;++f)addParam(macro(f,"edit_"+std::to_string(f),mn[f]));
  for(int f=0;f<12;++f)addParam(boolParam(("edit_lock_"+std::to_string(f)).c_str(),("Lock "+std::string(mn[f])).c_str(),false));
  for(int f=0;f<12;++f)addParam(opParam(f,"op_edit_"+std::to_string(f),on[f]));
  for(int f=0;f<12;++f)addParam(boolParam(("op_edit_lock_"+std::to_string(f)).c_str(),("Lock "+std::string(on[f])).c_str(),false));
  std::vector<std::string> alg;for(auto n:ion::algorithms)alg.push_back(n);
  addParam(choiceParam("algorithm","Algorithm",alg));addParam(boolParam("algo_lock","Lock Algo",false));
  addParam(boolParam("pad_lock","Pad Lock",false));
  std::vector<std::string>rs={"KICK","SNARE","CLOSED HAT","OPEN HAT","RIDE","CRASH","PERC","RIM","CLAP","METAL","BELL","TOM","FX"};
  addParam(choiceParam("role","Role",rs));
  for(auto s:{"Dice Pad","Dice Kit","Undo Dice","Unlock All","Prev Kit","Next Kit"}){std::string id=s;for(char&c:id)if(c==' ')c='_';addParam(boolParam(id.c_str(),s,false));}
  for(int p=0;p<16;++p)addParam(boolParam(("hit_"+std::to_string(p)).c_str(),("Hit "+std::to_string(p+1)).c_str(),false));
  for(int p=0;p<16;++p){auto r=ion::initial(p);for(int f=0;f<ion::Stride;++f){
   std::string id="p"+std::to_string(p+1)+"_"+std::to_string(f),nm="P"+std::to_string(p+1)+" "+std::to_string(f);Param pr;
   if(f<16)pr=macro(f,id,nm);else if(f==29)pr=choiceParam(id.c_str(),nm.c_str(),rs);else if(f==30)pr=choiceParam(id.c_str(),nm.c_str(),alg);
   else if(f>=32&&f<104)pr=opParam((f-32)%12,id,nm);else pr=boolParam(id.c_str(),nm.c_str(),false);
   pr.def=r[f];addParam(pr);
  }}
  export_=std::make_unique<ion::ExportControl>(*this,ExportBase);
  addParam(choiceParam("pattern_length","Pattern Length",{"1 BAR","2 BARS","4 BARS"}));
  addParam(choiceParam("pattern_style","Pattern Style",{"STRAIGHT","HALFTIME","BROKEN"}));
  addParam(floatParam("pattern_swing","Swing",0,65,0,"%",0));
  addParam(floatParam("pattern_humanize","Humanize",0,30,8,"ms",0));
  for(auto title:{"Kick","Snare","Hat","Perc"})addParam(floatParam(("pattern_density_"+std::string(title)).c_str(),(std::string(title)+" Density").c_str(),0,100,title==std::string("Perc")?25:50,"%",0));
  addParam(choiceParam("pattern_division","Hat Division",{"1/4","1/8","1/16","1/32"},1));
  addParam(floatParam("pattern_velocity","Velocity",35,110,90,"",0));
  addParam(floatParam("pattern_accent","Accent",0,50,22,"%",0));
  addParam(floatParam("pattern_bpm","Preview BPM",30,240,130,"BPM",1));
  for(auto title:{"Preview","Follow Host","Roll Pattern","Undo Pattern"})addParam(boolParam(("pattern_"+std::string(title)).c_str(),title,false));
  for(int pad=0;pad<16;++pad)addParam(boolParam(("pattern_lock_"+std::to_string(pad)).c_str(),("Pattern Lock "+std::to_string(pad+1)).c_str(),false));
  for(int pad=0;pad<16;++pad)addParam(intParam(("pattern_seed_"+std::to_string(pad)).c_str(),("Pattern Seed "+std::to_string(pad+1)).c_str(),1,16777215,7919*(pad+1)));
  addParam(choiceParam("main_view","Main View",{"SOUND","PATTERN"}));
  for(int n=0;n<16;++n)addParam(floatParam(("main_control_"+std::to_string(n)).c_str(),("Main Control "+std::to_string(n+1)).c_str(),0,1,0));
  for(int n=0;n<16;++n)addParam(intParam(("pattern_hits_"+std::to_string(n)).c_str(),("Pattern Hits "+std::to_string(n+1)).c_str(),0,128,0));
  addParam(boolParam("pattern_roll_pad","Roll Pad Pattern",false));
  addParam(choiceParam("material_edit","Voice Model",{"CLASSIC","RUBBER","METAL"}));
  for(int pad=0;pad<16;++pad)addParam(choiceParam(("material_"+std::to_string(pad)).c_str(),("Pad Model "+std::to_string(pad+1)).c_str(),{"CLASSIC","RUBBER","METAL"}));
  for(int op=0;op<6;++op)addParam(boolParam(("op_enabled_view_"+std::to_string(op)).c_str(),("Diagram OP "+std::to_string(op+1)).c_str(),true));
  addParam(floatParam("pattern_velocity_variation","Velocity Var",0,40,12,"",0));
  for(int i=PatternBase;i<Total;++i)paramsNonAuto(i);
  for(int i=1;i<DataBase;++i)paramsNonAuto(i);
  silent_.store(true);syncEditor();
  for(int k=0;k<4;++k){auto vals=defaults();for(int p=0;p<16;++p){auto r=ion::initial(p);if(k==1){r[ion::Bend]+=7;r[ion::Shape]=50;if(p==14){ion::tuneGlassRoomPercussion(p,r,true);}}if(k==2){r[ion::Metal]=75;r[30]=3;r[ion::Decay]*=1.3f;ion::tuneGlassRoomPercussion(p,r);vals[MaterialBase+p]=float(ion::glassRoomMaterial(p));}if(k==3){r[ion::Tone]=0;r[ion::Noise]=0;for(int o=1;o<6;++o)r[ion::op(o,ion::Enabled)]=0;}for(int f=0;f<ion::Stride;++f)vals[at(p,f)]=r[f];}vals[Kit]=float(k);addProgram(programs[k],vals);}
  silent_.store(false);
 }
 void startWorker(){running_.store(true);worker_=std::thread([this]{workerLoop();});}
 ~IONDRUM() override{running_.store(false);export_->cancel();if(worker_.joinable())worker_.join();}
 // Metadata automation flags are fixed at construction. UI proxies must not be replayed as independent musical state.
 void paramsNonAuto(int i){const_cast<mpc::Param&>(param(i)).automatable=false;}
 std::vector<float> defaults(){std::vector<float>v;v.reserve(numParams());for(int i=0;i<numParams();++i)v.push_back(get(i));return v;}
 void parameterChanged(int i,float v) override{
  if(quiet_||silent_.load())return;
  if(i==PVelocityVariation){patternDirty_.store(true);mainDirty_.store(true);return;}
  if(i>=MaterialEdit){if(i==MaterialEdit){bool old=quiet_;quiet_=true;set(MaterialBase+padIndex(),v);quiet_=old;uiDirty_.store(true);}else if(i<OpEnabledView)syncEditor();return;}
  if(i>=PControls&&i<PActivity){int target=getBool(PView)?patternControl(i-PControls):MacroBase+i-PControls;bool old=quiet_;quiet_=true;setNormalised(target,v);quiet_=old;if(target==PRoll)patternRoll_.store(true);else if(target==PUndo)patternUndo_.store(true);else if(target>=PatternBase)patternDirty_.store(true);else if(target>=MacroBase&&target<LockBase){quiet_=true;set(at(padIndex(),target-MacroBase),get(target));quiet_=false;}else if(target==Selected)syncEditor();mainDirty_.store(true);return;}
  if(i>=PatternBase){
   mainDirty_.store(true);if(i==PSelectedRoll){patternOnly_.store(padIndex());patternRoll_.store(true);return;}if(i==PView||i>=PActivity)return;
   if(i==PRoll){patternOnly_.store(-1);patternRoll_.store(true);}else if(i==PUndo)patternUndo_.store(true);
   else if(i!=PPreview&&i!=PFollow&&i!=PBpm&&!(i>=PLocks&&i<PSeeds))patternDirty_.store(true);
   return;
  }
  if(i>=ExportBase){export_->changed(i-ExportBase);return;}
  int p=std::clamp(getInt(Selected),0,15),o=std::clamp(getInt(SelectedOp),0,5);quiet_=true;
  if(i==Selected||i==SelectedOp)syncEditor();
  else if(i>=MacroBase&&i<LockBase)set(at(p,i-MacroBase),v);
  else if(i>=LockBase&&i<OpBase)set(at(p,16+i-LockBase),v);
  else if(i>=OpBase&&i<OpLockBase){set(at(p,ion::op(o,i-OpBase)),v);if(i==OpBase+ion::Enabled){set(OpEnabledView+o,v);uiDirty_.store(true);}}
  else if(i>=OpLockBase&&i<Algorithm)set(at(p,ion::opLock(o,i-OpLockBase)),v);
  else if(i>=Algorithm&&i<=Role)set(at(p,i==Algorithm?30:(i==AlgoLock?31:(i==PadLock?28:29))),v);
  else if(i>=DicePad&&i<=Next){pendingPad_.store(p);requests_.fetch_or(1u<<(i-DicePad));}
  else if(i>=TriggerBase&&i<DataBase){triggers_.fetch_or(1u<<(i-TriggerBase));set(Selected,float(i-TriggerBase));syncEditor();}
  else if(i>=DataBase&&((i-DataBase)/ion::Stride)==p)syncEditor();
  quiet_=false;mainDirty_.store(true);
 }
 void syncEditor(){bool old=quiet_;quiet_=true;int p=std::clamp(getInt(Selected),0,15),o=std::clamp(getInt(SelectedOp),0,5);
  for(int f=0;f<16;++f)set(MacroBase+f,get(at(p,f)));
  for(int f=0;f<12;++f){set(LockBase+f,get(at(p,16+f)));set(OpBase+f,get(at(p,ion::op(o,f))));set(OpLockBase+f,get(at(p,ion::opLock(o,f))));}
  set(MaterialEdit,get(MaterialBase+p));for(int n=0;n<6;++n)set(OpEnabledView+n,get(at(p,ion::op(n,ion::Enabled))));
  set(Algorithm,get(at(p,30)));set(AlgoLock,get(at(p,31)));set(PadLock,get(at(p,28)));set(Role,get(at(p,29)));quiet_=old;mainDirty_.store(true);uiDirty_.store(true,std::memory_order_release);}
 void lockState(){stateMutex_.lock();}
 void unlockState(){stateMutex_.unlock();}
 void beginRestore(){patternRestored_.store(true);patternDirty_.store(true);patternRoll_.store(false);patternUndo_.store(false);export_->clearCommands();serial_.fetch_add(1);silent_.store(true);requests_.store(0);triggers_.store(0);}
 void endRestore(){bool old=quiet_;quiet_=true;export_->restoreView();quiet_=old;syncEditor();mainDirty_.store(false);silent_.store(false);serial_.fetch_add(1);}
 bool formatValue(int i,float v,std::string&out) override{
  if(i>=MaterialEdit)return false;
  if(i>=PControls&&i<PActivity){int target=getBool(PView)?patternControl(i-PControls):MacroBase+i-PControls;auto&pr=param(target);float plain=pr.toPlain(v);if(!formatValue(target,plain,out))out=pr.display(plain);return true;}
  if(i>=PatternBase)return false;
  if(i>=ExportBase)return export_->display(i-ExportBase,out);
  if(i==Selected){out="PAD "+std::to_string(int(v)+1)+" / "+ion::padNames[std::clamp(int(v),0,15)];return true;}
  if(i==SelectedOp){out="OP "+std::to_string(int(v)+1);return true;}
  if(i==Algorithm){const char*shortNames[]={"3 PAIRS","2 STACKS","6 STACK","METAL","5 TO 1","SPLIT","ADD","CROSS"};out=shortNames[std::clamp(int(v),0,7)];return true;}
  if(i==MacroBase+ion::Choke){out=int(v)==0?"OFF":"G "+std::to_string(int(v));return true;}
  if(i==MacroBase+ion::Pan){out=std::fabs(v)<.5f?"C":std::to_string(int(std::fabs(v)))+(v<0?" L":" R");return true;}
  if((i>=MacroBase&&i<LockBase)||(i>=OpBase&&i<OpLockBase)||i==Master){auto unit=param(i).unit;if(!unit.empty()){char value[48];if(unit=="Hz"&&v>=1000)std::snprintf(value,sizeof(value),"%.1f kHz",v/1000);else std::snprintf(value,sizeof(value),"%.*f %s",param(i).decimals,double(v),unit.c_str());out=value;return true;}}
  return false;}
 void prepare(double sr,int) override{sr_=float(std::clamp(sr,22050.,192000.));for(int i=0;i<=2048;++i)sine_[i]=std::sin(float(i)*mpc::dsp::kTwoPi/2048);
  for(size_t i=0;i<voices_.size();++i)voices_[i].noise.reseed(uint32_t(i+1)*7919u);
  master_.setTime(10,sr_);master_.snap(mpc::dsp::dbToGain(get(Master)));for(int p=0;p<16;++p)refresh(p);reset();}
 void reset() override{for(auto&v:voices_)v.active=false;std::fill(room_.begin(),room_.end(),0);roomPos_=0;dcL_.prepare(sr_);dcR_.prepare(sr_);dcL_.reset();dcR_.reset();triggers_.store(0);previewBeat_=0;lastPatternBeat_=-1;wasPatternPlaying_=false;}
 void refresh(int p){auto before=serial_.load(std::memory_order_acquire);if(before&1)return;ion::Raw candidate;for(int f=0;f<ion::Stride;++f){float v=get(at(p,f));candidate[f]=std::isfinite(v)?v:ion::initial(p)[f];}if(before!=serial_.load(std::memory_order_acquire))return;raw_[p]=candidate;patches_[p]=ion::compile(candidate,sr_,getInt(MaterialBase+p));}
 void process(mpc::ProcessContext&ctx) override{
  // Coefficient preparation is bounded to one pad per callback, outside sample loops.
  if(!transaction_.load(std::memory_order_acquire)){refresh(refreshPad_);refreshPad_=(refreshPad_+1)%16;}
  master_.setTarget(mpc::dsp::dbToGain(get(Master)));unsigned hits=triggers_.exchange(0);for(int p=0;p<16;++p)if(hits&(1u<<p))hit(p,.85f);
  patternPublished_.read(audioPattern_,patternRevision_);
  bool host=ctx.transport.valid&&ctx.transport.playing&&ctx.transport.ppqValid;
  bool playing=getBool(PPreview)||(getBool(PFollow)&&host);
  double bpm=host&&ctx.transport.tempoValid?ctx.transport.bpm:get(PBpm);if(!std::isfinite(bpm))bpm=130;bpm=std::clamp(bpm,30.,240.);
  double start=getBool(PFollow)&&host?ctx.transport.ppqPos:previewBeat_;
  if(!std::isfinite(start))start=0;
  double increment=bpm/(60.*sr_),length=audioPattern_.bars*4.;
  if(playing&&(!wasPatternPlaying_||start<lastPatternBeat_||start-lastPatternBeat_>.5))lastPatternBeat_=start-increment;
  if(!playing&&wasPatternPlaying_)for(auto&v:voices_)v.choke();
  wasPatternPlaying_=playing;
  // Build bounded per-frame hit masks once per block, never scan the grid per sample.
  scheduled_.fill(0);
  if(playing){double end=start+ctx.numFrames*increment;long cycle=long(std::floor(start/length));
   for(int pad=0;pad<16;++pad)for(int step=0;step<audioPattern_.bars*32;++step){int index=pad*ion::PatternSteps+step;if(!audioPattern_.velocity[index])continue;
    double beat=ion::patternBeat(step,get(PSwing));
    for(long c=cycle-1;c<=cycle+1;++c){double when=c*length+beat;if(when<=lastPatternBeat_||when>=end)continue;
     int frame=std::max(0,int(std::ceil((when-start)/increment-1e-7)));if(frame<ctx.numFrames&&frame<512){scheduled_[frame]|=uint16_t(1u<<pad);scheduledVelocity_[frame*16+pad]=audioPattern_.velocity[index];}
    }
   }
   lastPatternBeat_=end-increment;
  }
  int e=0;for(int s=0;s<ctx.numFrames;++s){while(e<ctx.numMidiEvents&&ctx.midi[e].sampleOffset<=s){auto&m=ctx.midi[e++];if(m.isNoteOn()){int p=notePad(m.note());if(p>=0)hit(p,m.velocity()/127.f);}else if(m.isAllNotesOff())for(auto&v:voices_)v.choke();}
   if(s<512&&scheduled_[s])for(int pad=0;pad<16;++pad)if(scheduled_[s]&(1u<<pad))hit(pad,scheduledVelocity_[s*16+pad]/127.f);
   float l=0,r=0,send=0;for(auto&v:voices_)if(v.active){float y=v.next(sine_);l+=y*v.p.gl;r+=y*v.p.gr;send+=y*v.p.send*.12f;}
   float a=room_[roomPos_],b=room_[(roomPos_+431)%room_.size()];room_[roomPos_]=send+a*.48f;roomPos_=(roomPos_+1)%room_.size();
   float g=master_.process();if(ctx.numOutputs>0&&ctx.outputs[0])ctx.outputs[0][s]=mpc::dsp::softClip(dcL_.process(l+a*.4f)*g);
   if(ctx.numOutputs>1&&ctx.outputs[1])ctx.outputs[1][s]=mpc::dsp::softClip(dcR_.process(r+b*.4f)*g);
  }
  if(playing)previewBeat_=start+ctx.numFrames*increment;else previewBeat_=0;
 }
 static int notePad(int note){ // Default C Major ascending A bank. Also supports a separate chromatic octave block.
  constexpr int notes[]={24,26,28,29,31,33,35,36,38,40,41,43,45,47,48,50};
  for(int p=0;p<16;++p)if(note==notes[p])return p;
  return note>=72&&note<88?note-72:-1;
 }
 void hit(int p,float vel){int choke=patches_[p].choke;if(choke)for(auto&v:voices_)if(v.active&&v.p.choke==choke)v.choke();
  int chosen=-1;for(int i=0;i<16;++i)if(!voices_[i].active){chosen=i;break;}if(chosen<0){chosen=steal_;steal_=(steal_+1)%16;}
  voices_[chosen].start(patches_[p],vel,sr_);
 }
 void randomize(int only){ // Worker only. Parameters remain atomic and stable-ID serialized.
  undoCount_=0;serial_.fetch_add(1);transaction_.store(true,std::memory_order_release);
  for(int p=0;p<16;++p){if((only>=0&&p!=only)||getBool(at(p,28)))continue;ion::Raw r;for(int f=0;f<ion::Stride;++f)r[f]=get(at(p,f));auto target=r;
   int role=int(r[29]),material=getInt(MaterialBase+p);auto range=[this](float a,float b){return a+(b-a)*rng_.nextFloat();};
   target[ion::Pitch]=range(-6,6);target[ion::Tone]=range(role==0?4:25,role==0?40:85);target[ion::Shape]=range(0,90);target[ion::Feedback]=range(0,role==0?22:55);
   target[ion::Attack]=range(.15f,role==0?2:5);target[ion::Decay]=range(role==2?35:120,role==2?180:(role==3||role==5||role==10?1300:650));
   target[ion::Punch]=range(25,90);target[ion::Bend]=range(role==0?15:0,role==0?40:12);target[ion::Metal]=range(role<2?0:25,role<2?30:95);
   target[ion::Noise]=range(role==1||role==8?35:0,role==1||role==8?85:30);target[ion::Drive]=range(0,40);target[ion::Filter]=range(role==0?1500:6000,17000);
   bool anyOpLock=false;for(int f=104;f<176;++f)anyOpLock|=r[f]>.5f;
   if(material==0&&r[31]<.5f&&!anyOpLock)target[30]=float(role==0?0:(rng_.next()%6));
   for(int o=0;o<6;++o){for(int f=0;f<12;++f){int k=ion::op(o,f);if(r[ion::opLock(o,f)]>.5f)continue;
     if(f==ion::Enabled)target[k]=o==0?1:(o<4?1:(rng_.nextFloat()>.45f?1:0));
     else if(f==ion::Ratio)target[k]=o==0?1:range(.5f,role==0?3:8);
     else if(f==ion::OpLevel)target[k]=range(o==0?75:25,o==0?95:85);
     else if(f==ion::OpDecay)target[k]=range(o%2?20:150,o%2?250:900);
     else if(f==ion::OpAttack)target[k]=range(.1f,3);
     else if(f==ion::Fine)target[k]=range(-12,12);
     else if(f==ion::Mode)target[k]=(role>=2&&o>0&&rng_.nextFloat()>.75f)?1:0;
     else if(f==ion::Fixed)target[k]=range(role<2?60:300,role<2?600:7000);
     else if(f==ion::Release)target[k]=range(20,250);
     else if(f==ion::Wave)target[k]=role==0?0:(rng_.nextFloat()<.8f?0:1);
     else if(f==ion::Velocity)target[k]=range(45,90);
     else if(f==ion::Phase)target[k]=range(0,360);
   }}
   // Material Dice keeps the chosen FM graph and constrains source spectra.
   if(material){
    target[ion::Tone]=range(material==1?18:40,material==1?55:78);
    target[ion::Feedback]=range(0,material==1?20:42);target[ion::Metal]=range(material==1?0:55,material==1?15:95);
    target[ion::Noise]=range(0,material==1?8:10);target[ion::Bend]=range(material==1?6:0,material==1?22:5);
    for(int o=0;o<6;++o){
     auto setFree=[&](int f,float value){if(r[ion::opLock(o,f)]<.5f)target[ion::op(o,f)]=value;};
     static const float rubber[]={.5f,1,2,3},metal[]={.71f,1.414f,1.618f,2.71f,3.13f,5.07f,7.19f};
     setFree(ion::Mode,0);setFree(ion::Ratio,o==0?1:(material==1?rubber[rng_.next()%4]:metal[rng_.next()%7]));
     setFree(ion::Fine,range(material==1?-3:-10,material==1?3:10));setFree(ion::Wave,0);
     setFree(ion::OpDecay,range(o%2?15:100,o%2?(material==1?110:180):650));
    }
   }
   for(int f=0;f<12;++f)if(r[16+f]>.5f)target[f]=r[f];
   bool carrier=false;for(int o=0;o<6;++o)if((ion::carriers[int(target[30])]&(1u<<o))&&target[ion::op(o,ion::Enabled)]>.5f&&target[ion::op(o,ion::OpLevel)]>1)carrier=true;
   if(!carrier)continue;
   for(int f=0;f<104;++f){bool editable=f<12||f==30||(f>=32&&f<104);if(!editable||target[f]==r[f])continue;
    int index=at(p,f);undo_[undoCount_++]={index,r[f],target[f]};bool old=quiet_;quiet_=true;set(index,target[f]);quiet_=old;
   }
  }
  transaction_.store(false,std::memory_order_release);serial_.fetch_add(1);syncEditor();
 }
 void undo(){serial_.fetch_add(1);transaction_.store(true);bool old=quiet_;quiet_=true;for(int i=0;i<undoCount_;++i){auto&u=undo_[i];if(std::fabs(get(u.index)-u.after)<.002f)set(u.index,u.before);}quiet_=old;undoCount_=0;transaction_.store(false);serial_.fetch_add(1);syncEditor();}
 void service(){std::lock_guard<std::mutex> guard(stateMutex_);unsigned q=requests_.exchange(0);if(!q||silent_.load())return;
  if(q&1)randomize(pendingPad_.load());if(q&2)randomize(-1);if(q&4)undo();
  if(q&8){bool old=quiet_;quiet_=true;for(int p=0;p<16;++p)for(int f=16;f<176;++f)if(f<=28||f==31||f>=104)set(at(p,f),0);for(int p=0;p<16;++p){set(PLocks+p,0);notifyHostParameterChanged(PLocks+p);}quiet_=old;syncEditor();}
  if(q&48){int k=(getInt(Kit)+(q&16?3:1))%4;beginRestore();setProgram(k);endRestore();programDirty_.store(true);}
 }
private:
 struct Change{int index;float before,after;};
 static thread_local bool quiet_;
 std::atomic<bool>silent_{true},running_{false},transaction_{false},uiDirty_{false},programDirty_{false};std::atomic<unsigned>requests_{0},triggers_{0};std::atomic<int>pendingPad_{0};
 std::unique_ptr<ion::ExportControl>export_;
 int padIndex(){return std::clamp(getInt(Selected),0,15);}
 static int patternControl(int n){static const int indices[]={PLength,PStyle,PSwing,PVelocityVariation,PKick,PSnare,PHat,PPerc,PDivision,PVelocity,PAccent,PBpm,PPreview,PFollow,Selected,Master};return indices[std::clamp(n,0,15)];}
 std::atomic<bool>mainDirty_{true},patternRestored_{false};
 void syncMain(){std::lock_guard<std::mutex>guard(stateMutex_);if(!mainDirty_.exchange(false))return;bool old=quiet_;quiet_=true;for(int n=0;n<16;++n){set(PControls+n,getNormalised(getBool(PView)?patternControl(n):MacroBase+n));notifyHostParameterChanged(PControls+n);}quiet_=old;}
 ion::AtomicPattern patternPublished_;ion::PatternData audioPattern_;unsigned patternRevision_=0;
 std::atomic<int>patternOnly_{-1};
 std::atomic<bool>patternDirty_{true},patternRoll_{false},patternUndo_{false};
 std::array<float,16>patternBefore_{},patternAfter_{};bool patternHasUndo_=false;
 std::array<uint16_t,512>scheduled_{};std::array<uint8_t,512*16>scheduledVelocity_{};
 double previewBeat_=0,lastPatternBeat_=-1;bool wasPatternPlaying_=false;
 ion::PatternSettings patternSettings(){ion::PatternSettings s;s.bars=1<<std::clamp(getInt(PLength),0,2);s.style=getInt(PStyle);s.division=getInt(PDivision);s.velocityVariation=get(PVelocityVariation);s.velocity=get(PVelocity);s.accent=get(PAccent);for(int n=0;n<4;++n)s.density[n]=get(PKick+n);for(int p=0;p<16;++p){s.roles[p]=getInt(at(p,29));s.seeds[p]=uint32_t(getInt(PSeeds+p));}return s;}
 void servicePattern(){std::lock_guard<std::mutex>guard(stateMutex_);if(silent_.load())return;
  bool roll=patternRoll_.exchange(false),undo=patternUndo_.exchange(false),dirty=patternDirty_.exchange(false);bool old=quiet_;quiet_=true;
  if(roll){int only=patternOnly_.load();patternHasUndo_=true;for(int p=0;p<16;++p){patternBefore_[p]=get(PSeeds+p);if((only<0||only==p)&&!getBool(PLocks+p))set(PSeeds+p,float(1+rng_.next()%16777214));patternAfter_[p]=get(PSeeds+p);}dirty=true;}
  if(undo&&patternHasUndo_){for(int p=0;p<16;++p)if(get(PSeeds+p)==patternAfter_[p])set(PSeeds+p,patternBefore_[p]);patternHasUndo_=false;dirty=true;}
  quiet_=old;if(dirty){bool restored=patternRestored_.exchange(false);auto d=ion::generatePattern(patternSettings());patternPublished_.publish(d);quiet_=true;if(!restored)for(int p=0;p<16;++p){int count=0;for(int t=0;t<d.bars*32;++t)count+=d.velocity[p*ion::PatternSteps+t]!=0;set(PActivity+p,float(count));notifyHostParameterChanged(PActivity+p);}quiet_=old;}
 }

 std::mutex stateMutex_;std::atomic<uint32_t>serial_{0};std::thread worker_;mpc::dsp::Xorshift32 rng_{0xa382713u};std::array<Change,1664>undo_{};int undoCount_=0;
 std::array<ion::Raw,16>raw_{};std::array<ion::Patch,16>patches_{};std::array<ion::Voice,16>voices_{};
 std::array<float,2049>sine_{};std::array<float,5743>room_{};size_t roomPos_=0;int refreshPad_=0,steal_=0;float sr_=44100;
 mpc::dsp::Smoother master_;mpc::dsp::DCBlocker dcL_,dcR_;
 const char*programs[4]={"Deep Metal","Elastic","Glass Room","Init"};
 void flushUI(){if(!uiDirty_.exchange(false)||!effect_||!host_)return;bool old=quiet_;quiet_=true;for(int i=1;i<=Role;++i)notifyHostParameterChanged(i);for(int p=0;p<16;++p)notifyHostParameterChanged(at(p,28));notifyHostParameterChanged(MaterialEdit);for(int o=0;o<6;++o)notifyHostParameterChanged(OpEnabledView+o);quiet_=old;if(programDirty_.exchange(false))requestDisplayUpdate();}
 ion::ExportBank exportSnapshot(){std::lock_guard<std::mutex> guard(stateMutex_);ion::ExportBank bank;bank.master=get(Master);bank.selected=std::clamp(getInt(Selected),0,15);for(int p=0;p<16;++p)for(int f=0;f<ion::Stride;++f)bank.pads[p][f]=get(at(p,f));for(int p=0;p<16;++p)bank.materials[p]=getInt(MaterialBase+p);bank.pattern=ion::generatePattern(patternSettings());bank.swing=get(PSwing);bank.bpm=get(PBpm);return bank;}
 void workerLoop(){while(running_.load()){service();servicePattern();syncMain();export_->service([this]{return exportSnapshot();});flushUI();std::this_thread::sleep_for(std::chrono::milliseconds(5));}}
};
thread_local bool IONDRUM::quiet_=false;
static VstIntPtr ionDispatch(AEffect*e,VstInt32 code,VstInt32 i,VstIntPtr v,void*p,float o){auto*plug=static_cast<IONDRUM*>(e->object);bool restore=code==effSetChunk||code==effSetProgram;
 bool state=restore||code==effGetChunk;if(state)plug->lockState();if(restore)plug->beginRestore();auto result=mpc::detail::dispatcher(e,code,i,v,p,o);if(restore)plug->endRestore();if(state)plug->unlockState();return result;}
#ifndef ION_TEST
extern "C" MPC_EXPORT AEffect* VSTPluginMain(audioMasterCallback host){if(host&&host(nullptr,audioMasterVersion,0,0,nullptr,0)==0)return nullptr;auto*e=mpc::detail::createEffect(new IONDRUM,host);e->dispatcher=ionDispatch;static_cast<IONDRUM*>(e->object)->startWorker();return e;}
#if defined(__APPLE__)
extern "C" MPC_EXPORT AEffect* main_macho(audioMasterCallback h){return VSTPluginMain(h);}
#endif
#endif
