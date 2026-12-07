#include "../src/Core.h"
#include <iostream>
#include <functional>
int main(int argc,char**argv){int count=0;auto check=[&](bool value,const char*message){if(!value)throw std::runtime_error(message);++count;};
 const auto dir=crate::fs::temp_directory_path()/("crate-dice-test-"+std::to_string(std::random_device{}()));crate::fs::create_directories(dir);
 try{
 check(crate::classify("artist/kicks/kick_dry_01.wav")==crate::Role::Kick,"kick path");
 check(crate::classify("snares/BD_01.wav")==crate::Role::Kick,"file wins folder");
 check(crate::classify("SOPHIE_hihats/SOPHIE_hihat_01.wav")==crate::Role::Hat,"ambiguous hat");
 check(crate::classify("closed_hat_01.wav")==crate::Role::ClosedHat,"closed hat");
 check(crate::classify("open-hat-01.wav")==crate::Role::OpenHat,"open hat");
 check(crate::classify("loops/kick_01.wav")==crate::Role::Loop,"exclude loops");
 check(crate::classify("artist/absorbed.wav")==crate::Role::Unknown,"short tokens not substring");
 check(crate::classify("closed_hats/hat_01.wav")==crate::Role::ClosedHat,"specific parent refines hat");
 check(crate::classify("open_hats/closed_hat_01.wav")==crate::Role::ClosedHat,"specific filename wins");
 auto k=crate::emptyKit();crate::Catalog c;
 for(int n=0;n<3;++n)c.samples.push_back({dir/("kick"+std::to_string(n)+".wav"),crate::Role::Kick,dir});
 for(int n=0;n<6;++n)c.samples.push_back({dir/("perc"+std::to_string(n)+".wav"),crate::Role::Perc,dir});
 k.pads[0].sample=c.samples[0].path;k.pads[0].locked=true;k.pads[0].tune=-5;k.pads[0].decay=250;
 auto before=k;crate::roll(k,c,42);check(k.pads[0].sample==before.pads[0].sample,"lock preserves sample");check(k.pads[0].tune==-5&&k.pads[0].decay==250,"roll preserves parameters");
 std::set<crate::fs::path> perc;for(int i=8;i<12;++i)perc.insert(k.pads[i].sample);check(perc.size()==4,"distinct perc");check(k.pads[1].sample.empty(),"no pool preserves empty");
 for(auto&pad:k.pads)pad.locked=true;auto report=crate::roll(k,c,100);check(report.changed==0&&report.locked==16,"all locked");
 for(auto&pad:k.pads)pad.locked=false;k.pads[0].source=dir/"other";auto sample=k.pads[0].sample;crate::roll(k,c,5);check(k.pads[0].sample==sample,"source restriction");
 // Individual sound Dice changes one sample and keeps every other setting/lock.
 for(auto&pad:k.pads)pad.locked=false;k.pads[0].source=dir;k.pads[0].sample=c.samples[0].path;auto isolatedBefore=k;
 auto one=crate::rollPad(k,c,99,0);check(one.changed==1&&k.pads[0].sample!=isolatedBefore.pads[0].sample,"individual kick chooses a different candidate");
 for(int pad=1;pad<16;++pad)check(k.pads[pad].sample==isolatedBefore.pads[pad].sample&&k.pads[pad].locked==isolatedBefore.pads[pad].locked,"individual sound Dice preserves other pads");
 check(k.pads[0].tune==-5&&k.pads[0].decay==250,"individual sound Dice preserves tune and decay");k.pads[0].locked=true;auto heldSample=k.pads[0].sample;check(crate::rollPad(k,c,100,0).locked==1&&k.pads[0].sample==heldSample,"individual sound lock enforced");k.pads[0].locked=false;
 auto percBefore=k;crate::rollPad(k,c,101,8);for(int pad=9;pad<12;++pad)check(k.pads[8].sample!=k.pads[pad].sample&&k.pads[pad].sample==percBefore.pads[pad].sample,"individual percussion avoids occupied samples without moving them");
 k.name="Quote \" / Unicode kit";crate::saveKit(k,dir/"test.cdkit");auto loaded=crate::loadKit(dir/"test.cdkit");check(loaded.name==k.name&&loaded.pads[0].sample==k.pads[0].sample&&loaded.pads[0].tune==-5,"kit roundtrip");
 bool rejected=false;try{crate::saveKit(k,dir/"test.cdkit");}catch(...){rejected=true;}check(rejected,"no implicit overwrite");
 auto bad=k;bad.pads[1].decay=std::numeric_limits<float>::quiet_NaN();rejected=false;try{crate::saveKit(bad,dir/"bad.cdkit");}catch(...){rejected=true;}check(rejected,"reject NaN");check(!crate::fs::exists(dir/"bad.cdkit"),"no bad final file");
 {std::ofstream f(dir/"invalid.cdkit");f<<"CRATE_DICE_KIT 99\n";}rejected=false;try{crate::loadKit(dir/"invalid.cdkit");}catch(...){rejected=true;}check(rejected,"reject unknown version");
 auto missing=crate::scan({{dir/"missing",true}});check(!missing.errors.empty(),"report missing root");
 auto empty=crate::scan({{dir,false}});check(empty.samples.empty(),"disabled root");
 if(argc>1){auto catalog=crate::scan({{argv[1],true},{argv[1],true}});check(catalog.samples.size()==258,"real owner folder scan/dedup");int drums=0;for(const auto&s:catalog.samples)if(s.path.string().find("SOPHIE_drums")!=std::string::npos)++drums;check(drums==156,"real drum count");}
 auto portable=crate::emptyKit();auto source=dir/"source.wav";{std::ofstream f(source,std::ios::binary);f<<"RIFFxxxxWAVEtest";}portable.pads[0].sample=source;
 crate::collectKit(portable,dir/"Portable");crate::fs::remove(source);auto moved=crate::loadKit(dir/"Portable/Kit.cdkit");check(crate::fs::exists(moved.pads[0].sample),"portable survives source removal");
 auto failKit=portable;rejected=false;try{crate::collectKit(failKit,dir/"Failed");}catch(...){rejected=true;}check(rejected&&!crate::fs::exists(dir/"Failed")&&!crate::fs::exists(dir/"Failed.writing"),"failed collect cleans up");
 rejected=false;try{crate::collectKit(moved,dir/"Portable");}catch(...){rejected=true;}check(rejected,"no overwrite portable folder");
 std::ostringstream encoded;crate::encodeKit(moved,encoded);std::istringstream decoded(encoded.str());check(crate::decodeKit(decoded).pads[0].sample==moved.pads[0].sample,"memory state roundtrip");
 auto repeatKit=crate::emptyKit();repeatKit.pads[0].repeat=true;repeatKit.pads[0].repeatRate=7;std::ostringstream v3;crate::encodeKit(repeatKit,v3);std::istringstream read3(v3.str());auto round3=crate::decodeKit(read3);check(round3.pads[0].repeat&&round3.pads[0].repeatRate==7&&!round3.pads[1].repeat,"per-pad repeat kit v3");auto legacy=v3.str();legacy.replace(legacy.find("KIT 6"),5,"KIT 2");legacy=legacy.substr(0,legacy.find("REPEAT\n"));std::istringstream read2(legacy);check(!crate::decodeKit(read2).pads[0].repeat,"legacy v2 kit defaults repeat off");
 auto fxKit=repeatKit;fxKit.pads[0].pan=-37;fxKit.pads[0].filter=42;fxKit.pads[0].send=63;fxKit.pads[0].normalize=true;std::ostringstream v4;crate::encodeKit(fxKit,v4);std::istringstream in4(v4.str());auto fx4=crate::decodeKit(in4);check(fx4.pads[0].pan==-37&&fx4.pads[0].filter==42&&fx4.pads[0].send==63&&fx4.pads[0].normalize,"v4 FX sound kit roundtrip");auto old3=v4.str();old3.replace(old3.find("KIT 6"),5,"KIT 3");old3=old3.substr(0,old3.find("FX\n"));std::istringstream oldIn3(old3);auto oldKit3=crate::decodeKit(oldIn3);check(oldKit3.pads[0].pan==0&&oldKit3.pads[0].filter==0&&oldKit3.pads[0].send==100&&!oldKit3.pads[0].normalize,"v3 defaults preserve dry centered playback");
 auto distKit=fxKit;distKit.pads[0].distortion=73;std::ostringstream v5;crate::encodeKit(distKit,v5);std::istringstream read5(v5.str());check(crate::decodeKit(read5).pads[0].distortion==73,"v5 pad distortion saved");auto old4=v5.str();old4.replace(old4.find("KIT 6"),5,"KIT 4");old4=old4.substr(0,old4.find("PAD_DISTORTION\n"));std::istringstream read4(old4);check(crate::decodeKit(read4).pads[0].distortion==0,"old v4 kit starts with pad distortion off");
 auto typed=distKit;typed.pads[0].distortionMode=2;std::ostringstream v6;crate::encodeKit(typed,v6);std::istringstream read6(v6.str());check(crate::decodeKit(read6).pads[0].distortionMode==2,"v6 retains pad distortion type");auto legacy5=v6.str();legacy5.replace(legacy5.find("KIT 6"),5,"KIT 5");legacy5=legacy5.substr(0,legacy5.find("PAD_DISTORTION_TYPE\n"));std::istringstream input5(legacy5);auto old5=crate::decodeKit(input5);check(old5.pads[0].distortion==73&&old5.pads[0].distortionMode==0,"v5 retains drive and defaults SOFT");
 auto limited=crate::scan({{dir/"Portable",true}},0);check(limited.truncated,"bounded scan");
 std::cout<<count<<" checks passed\n";crate::fs::remove_all(dir);return 0;
 }catch(const std::exception&e){std::cerr<<e.what()<<'\n';crate::fs::remove_all(dir);return 1;}}
