// Touch/Q-Link export controller. Filesystem work is serviced only by the worker.
#pragma once
#include "Export.h"
#include <atomic>
namespace ion {
struct AtomicText {
 std::array<std::atomic<unsigned char>,256>bytes{};
 void store(const std::string&s){size_t n=std::min<size_t>(255,s.size());for(size_t i=0;i<n;++i)bytes[i].store((unsigned char)s[i]);bytes[n].store(0);}
 std::string read()const{std::string s;for(size_t i=0;i<255;++i){char c=char(bytes[i].load());if(!c)break;s+=c;}return s;}
};
class ExportControl {
public:
 enum {View,Format,Layers,Cursor,NamePos,Letter,Write,Choose,Up,Drives,Use,Prev,Next,Open,Close,EditName,NameDone,SetLetter,Backspace,Clear,Busy,Progress,Status,FolderText,NameText,PageText,Row0,RowEnd=Row0+8,RowText0=RowEnd,RowTextEnd=RowText0+8,Key0=RowTextEnd,KeyEnd=Key0+39,Mark0=KeyEnd,Count=Mark0+8};
 static constexpr const char*alphabet="ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789 _-";
 explicit ExportControl(mpc::Plugin&p,int base):p_(p),base_(base){
  using namespace mpc;
  for(int f=0;f<Count;++f){auto id="export_"+std::to_string(f),name="Export "+std::to_string(f);Param param=boolParam(id.c_str(),name.c_str(),false);
   if(f==View)param=choiceParam(id.c_str(),"Export View",{"FORM","FOLDER","NAME"});
   if(f==Format)param=choiceParam(id.c_str(),"Export Type",{"XPM KIT + WAV","PAD WAV + FX","MIDI FOR XPM","MIDI FOR ION"});
   if(f==Layers)param=choiceParam(id.c_str(),"Vel Layers",{"1 LAYER","4 LAYERS"},1);
   if(f==Cursor)param=intParam(id.c_str(),"Folder Item",0,4095,0);
   if(f==NamePos)param=intParam(id.c_str(),"Name Pos",0,24,7);
   if(f==Letter){std::vector<std::string>chars;for(int c=0;c<39;++c)chars.push_back(alphabet[c]==' '?"SPACE":std::string(1,alphabet[c]));param=choiceParam(id.c_str(),"Letter",chars);}
   if(f==Progress)param=intParam(id.c_str(),"Progress",0,100,0,"%");
   if((f>=Status&&f<=PageText)||(f>=RowText0&&f<RowTextEnd))param=floatParam(id.c_str(),name.c_str(),0,1,0);
   param.automatable=false;p_.addParam(param);
  }
  text_[0].store("Choose an output folder");text_[1].store("NO FOLDER SELECTED");text_[2].store(name_);text_[3].store("STORAGE");
 }
 void changed(int f){if(internal_)return;if(f<0||f>=Count||f==View||f==Busy||f==Progress||(f>=Status&&f<=PageText)||(f>=RowText0&&f<RowTextEnd)||f>=Mark0)return;events_[f/32].fetch_or(1u<<(f%32));}
 void cancel(){closing_.store(true);}
 void clearCommands(){for(auto&e:events_)e.store(0);}
 void restoreView(){clearCommands();}
 bool display(int f,std::string&out){if(f==Progress){out=std::to_string(p_.getInt(base_+Progress))+"%";return true;}int i=-1;if(f>=Status&&f<=PageText)i=f-Status;else if(f>=RowText0&&f<RowTextEnd)i=4+f-RowText0;if(i<0)return false;out=text_[i].read();return true;}
 void service(const std::function<ExportBank()>&snapshot){
  unsigned q[3];bool any=false;for(int n=0;n<3;++n){q[n]=events_[n].exchange(0);any|=q[n]!=0;}if(!any)return;
  if(std::getenv("ION_DRUM_TEST_MODE"))return;
  auto has=[&](int f){return (q[f/32]&(1u<<(f%32)))!=0;};
  try{
   if(has(Format)||has(Layers))status("XPM prints pad synthesis. Send is included only in PAD WAV + FX.");
   if(has(EditName)){put(NamePos,float(std::min<size_t>(24,name_.size())));put(View,2);}
   if(has(NameDone)||has(Close))put(View,0);
   if(has(Clear)){name_.clear();put(NamePos,0);nameChanged();}
   if(has(Backspace)){if(!name_.empty())name_.pop_back();put(NamePos,float(name_.size()));nameChanged();}
   if(has(SetLetter))setLetter(alphabet[std::clamp(p_.getInt(base_+Letter),0,38)]);
   for(int k=Key0;k<KeyEnd;++k)if(has(k)){if(name_.size()<24)name_+=alphabet[k-Key0];put(NamePos,float(name_.size()));nameChanged();}
   if(has(Choose)){discover();put(View,1);}
   if(has(Drives)){discover();put(View,1);}
   if(has(Up)){if(!current_.empty()){bool root=false;for(auto&r:roots_)root|=r==current_;if(root)showRoots();else open(current_.parent_path());}}
   if(has(Prev)||has(Next)){int c=p_.getInt(base_+Cursor)+(has(Prev)?-8:8);put(Cursor,float(std::clamp(c,0,std::max(0,int(rows_.size())-1))));}
   if(has(Cursor)||has(Prev)||has(Next))refreshRows();
   if(has(Open))openSelected();
   for(int f=Row0;f<RowEnd;++f)if(has(f)){int cursor=std::clamp(p_.getInt(base_+Cursor),0,std::max(0,int(rows_.size())-1));int index=cursor/8*8+f-Row0;if(index<int(rows_.size())){put(Cursor,float(index));openSelected();}}
   if(has(Use)){if(current_.empty())throw std::runtime_error("Open a folder, then USE THIS FOLDER");destination_=current_;publish(FolderText,destination_.string());put(View,0);status("Output folder selected");}
   if(has(Write)){
    if(destination_.empty())throw std::runtime_error("Choose an output folder first");if(name_.empty())throw std::runtime_error("Enter a name first");
    put(Busy,1);put(Progress,0);status("Rendering. You can keep playing on other tabs.");
    auto bank=snapshot();fs::path result;
    if(p_.getInt(base_+Format)==0)result=exportKit(bank,destination_,name_,p_.getInt(base_+Layers)==0?1:4,[this](int n,int total){if(closing_.load())throw std::runtime_error("Export cancelled");put(Progress,float(n*100/total));});
    else if(p_.getInt(base_+Format)==1)result=exportPad(bank,destination_,name_);
    else result=exportPattern(bank,destination_,name_,p_.getInt(base_+Format)==3);
    put(Progress,100);put(Busy,0);status("SAVED: "+result.filename().string());
   }
  }catch(const std::exception&e){put(Busy,0);status(std::string("ERROR: ")+e.what());}
 }
private:
 inline static thread_local bool internal_=false;
 std::atomic<bool>closing_{false};
 mpc::Plugin&p_;int base_;std::array<std::atomic<unsigned>,3>events_{};std::array<AtomicText,12>text_{};
 std::string name_="ION KIT";std::vector<fs::path>roots_,rows_;fs::path current_,destination_;
 void put(int f,float v){bool old=internal_;internal_=true;p_.set(base_+f,v);p_.notifyHostParameterChanged(base_+f);internal_=old;}
 void publish(int f,const std::string&s){int t=f<=PageText?f-Status:4+f-RowText0;text_[t].store(s);float v=p_.getNormalised(base_+f)+.01f;if(v>=1)v=0;p_.setNormalised(base_+f,v);p_.notifyHostParameterChanged(base_+f);}
 void status(const std::string&s){publish(Status,s);}
 void nameChanged(){publish(NameText,name_);}
 void setLetter(char c){size_t pos=std::min<size_t>(std::clamp(p_.getInt(base_+NamePos),0,24),name_.size());if(pos<name_.size())name_[pos]=c;else if(name_.size()<24)name_+=c;put(NamePos,float(std::min<size_t>(24,pos+1)));nameChanged();}
 static bool below(const fs::path&p,const fs::path&r){auto a=p.begin(),b=r.begin();for(;b!=r.end();++a,++b)if(a==p.end()||*a!=*b)return false;return true;}
 bool allowed(const fs::path&p){for(auto&r:roots_)if(below(p,r))return true;return false;}
 void discover(){roots_.clear();if(const char*test=std::getenv("ION_DRUM_EXPORT_ROOT")){std::error_code ec;auto root=fs::canonical(test,ec);if(!ec)roots_.push_back(root);}
  else{std::ifstream mounts("/proc/mounts");std::string device,mount,type,rest;while(mounts>>device>>mount>>type){std::getline(mounts,rest);for(size_t n;(n=mount.find("\\040"))!=std::string::npos;)mount.replace(n,4," ");if((mount=="/nvme"||mount.rfind("/media/",0)==0)&&(type=="exfat"||type=="vfat"||type=="ext4"||type=="ntfs"||type=="fuseblk")){std::error_code ec;auto root=fs::canonical(mount,ec);if(!ec&&std::find(roots_.begin(),roots_.end(),root)==roots_.end())roots_.push_back(root);}}}
  std::sort(roots_.begin(),roots_.end());showRoots();if(roots_.empty())status("No storage found");
 }
 void showRoots(){current_.clear();rows_=roots_;put(Cursor,0);refreshRows();}
 void open(const fs::path&path){std::error_code ec;auto canonical=fs::canonical(path,ec);if(ec||!allowed(canonical)||!fs::is_directory(canonical))throw std::runtime_error("Folder unavailable");std::vector<fs::path>rows;fs::directory_iterator it(canonical,fs::directory_options::skip_permission_denied,ec),end;if(ec)throw std::runtime_error("Cannot read folder");size_t inspected=0;
  for(;it!=end;it.increment(ec)){if(ec){ec.clear();continue;}if(++inspected>20000||rows.size()>=4096)break;auto name=it->path().filename().string();if(name.empty()||name[0]=='.'||it->is_symlink(ec)||!it->is_directory(ec))continue;rows.push_back(it->path());}
  std::sort(rows.begin(),rows.end());current_=canonical;rows_=std::move(rows);put(Cursor,0);refreshRows();
 }
 void openSelected(){int i=p_.getInt(base_+Cursor);if(i>=0&&i<int(rows_.size()))open(rows_[i]);}
 void refreshRows(){int cursor=std::clamp(p_.getInt(base_+Cursor),0,std::max(0,int(rows_.size())-1));put(Cursor,float(cursor));int page=cursor/8;
  publish(PageText,current_.empty()?"STORAGE":current_.string());
  for(int n=0;n<8;++n){int i=page*8+n;publish(RowText0+n,i<int(rows_.size())?rows_[i].filename().string()+" /":"");put(Mark0+n,i<int(rows_.size())&&i==cursor?1:0);}
 }
};
}
