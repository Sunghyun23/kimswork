// Local development CLI; same core as the MPC instrument. No device connection.
#include "../src/Core.h"
#include "../src/Xpm.h"
#include <iostream>
int main(int argc,char**argv){try{
 if(argc<3)throw std::runtime_error("scan ROOT... | new KIT ROOT... | roll KIT ROOT... | collect KIT DEST");
 const std::string cmd=argv[1];std::vector<crate::Source> roots;
 if(cmd=="export"){if(argc!=4)throw std::runtime_error("export KIT DEST");std::cout<<crate::exportXpm(crate::loadKit(argv[2]),argv[3])<<'\n';return 0;}
 if(cmd=="collect"){if(argc!=4)throw std::runtime_error("collect KIT DEST");crate::collectKit(crate::loadKit(argv[2]),argv[3]);return 0;}
 int first=cmd=="scan"?2:3;for(int i=first;i<argc;++i)roots.push_back({argv[i],true});const auto catalog=crate::scan(roots);
 if(cmd=="scan"){std::array<int,17> count{};for(const auto&s:catalog.samples)++count[int(s.role)];for(int i=0;i<17;++i)if(count[i])std::cout<<crate::names[i]<<": "<<count[i]<<'\n';for(const auto&e:catalog.errors)std::cerr<<e<<'\n';return catalog.truncated?2:0;}
 if(cmd!="new"&&cmd!="roll")throw std::runtime_error("Unknown command");auto kit=cmd=="new"?crate::emptyKit():crate::loadKit(argv[2]);auto report=crate::roll(kit,catalog,std::random_device{}());crate::saveKit(kit,argv[2],cmd=="roll");std::cout<<report.changed<<" changed, "<<report.locked<<" locked, "<<report.missing.size()<<" missing role pools\n";
 }catch(const std::exception&e){std::cerr<<e.what()<<'\n';return 1;}return 0;}
