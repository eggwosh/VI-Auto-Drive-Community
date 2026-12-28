// Only the newly built adapter is mapped. The ASI and game are never loaded.
#include <sys/mman.h>
#include <cstdio>
#include <cassert>
#include <cstring>
#include <string>
#include <map>
#define MS __attribute__((ms_abi))
using P=void*;
using U=unsigned;
using Q=unsigned long long;
using W=char16_t;
using B=unsigned char;
B* base;
B fixture[4096];
std::map<std::u16string,std::u16string> ini;
std::string defaults,logfile;
int images=1, gpsCalls=0,missionCalls=0,notices=0,stops=0,cruises=0,fixes=0;
bool hasGPS=true,hasMission=true;
Q hash;
struct Point{float x,y,z,w;};
Point marker{31,52,12,0};
MS U filename(P p,W* path,U){
 assert(p==base);
 const W s[]=u"C:\\mods\\VIAutoDrive.asi";
 memcpy(path,s,sizeof s);return sizeof(s)/2-1;
}
MS P create(const W* path,U,U,P,U mode,U,P){
 if(mode==1){
  assert(std::u16string(path)==u"C:\\mods\\VIAutoDrive.ini");
  return defaults.empty()?&defaults:(P)-1;
 }
 assert(std::u16string(path)==u"C:\\mods\\VIAutoDrive.log");
 return &logfile;
}
MS int writeMock(P f,const char* b,U n,U* done,P){
 ((std::string*)f)->assign(b,n);*done=n;return 1;
}
MS int closeMock(P){return 1;}
MS U setting(const W*,const W* key,const W*,W* out,U max,const W*){
 auto s=ini[key].substr(0,max-1);
 memcpy(out,s.c_str(),2*(s.size()+1));return s.size();
}
MS int enumerate(P,P* list,U,U* n){
 *n=images*8;list[0]=list[1]=fixture;return 1;
}
MS int readMock(P,const B* src,P dst,Q n,Q*){
 if(src<fixture||src+n>fixture+sizeof fixture)return 0;
 memcpy(dst,src,n);return 1;
}
MS P kernel(const W*){return fixture;}
MS P resolve(P,const char* name){
 if(!strcmp(name,"GetPrivateProfileStringW"))return (P)setting;
 if(!strcmp(name,"K32EnumProcessModules"))return (P)enumerate;
 if(!strcmp(name,"ReadProcessMemory"))return (P)readMock;
 return nullptr;
}
MS void init(Q id){hash=id;++gpsCalls;}
MS P native(){
 static U yes;
 yes=hasGPS;
 if(hash==0x3954a11bdfd4e440ULL)return &yes;
 assert(hash==0x3c0878c4d64cf2f8ULL);
 return &marker;
}
MS int mission(Point* out){++missionCalls;*out={12,45,7,0};return hasMission?2:0;}
MS void notify(P,const char*){++notices;}
MS void fix(){++fixes;}
MS void stop(const char*){++stops;}
MS void cruise(P,const char*){++cruises;}
void stub(int r,P f){
 B* p=base+r;
 p[0]=0x48;p[1]=0xb8;memcpy(p+2,&f,8);p[10]=0xff;p[11]=0xe0;
}
void word(U r,U n){memcpy(fixture+r,&n,4);}
int main(int argc,char** argv){
 assert(argc==7);
 base=(B*)mmap(nullptr,0x38000,PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANONYMOUS,-1,0);
 assert(base!=MAP_FAILED);
 FILE* file=fopen(argv[1],"rb");assert(file);
 assert(fread(base+0x31000,1,0x4000,file)>0);fclose(file);
 auto addr=[&](int i){return base+std::stoul(argv[i],nullptr,16)-0x100000;};
 auto setup=(P(MS*)())addr(2);
 auto activate=(int(MS*)(Point*))addr(3);
 auto select=(int(MS*)(Point*))addr(4);
 auto traffic=(void(MS*)())addr(5);
 auto removed=(void(MS*)(P,const char*))addr(6);
 #define SLOT(r,f) *reinterpret_cast<P*>(base+r)=(P)f
 SLOT(0x170a8,kernel);SLOT(0x170b0,resolve);SLOT(0x171c8,filename);
 SLOT(0x17010,create);SLOT(0x17028,writeMock);SLOT(0x17030,closeMock);
 SLOT(0x172f8,init);SLOT(0x172f0,native);
 P host[32]={};host[25]=(P)notify;SLOT(0x23b78,host);
 stub(0x10f0,(P)mission);stub(0x1f80,(P)fix);stub(0x22c0,(P)cruise);stub(0x1780,(P)stop);
 assert(!mprotect(base+0x1000,0x2000,PROT_READ|PROT_EXEC));
 assert(!mprotect(base+0x31000,0x4000,PROT_READ|PROT_EXEC));
 word(60,128);word(128,0x4550);word(132,0x8664);word(152,0x20b);
 word(208,0xb000000);word(312,512);word(316,28);
 word(524,2);word(528,64);word(532,600);word(600,0x53445352);
 strcpy((char*)fixture+624,"game_scarlett_master.pdb");
 assert(!setup()&&logfile.find("inactive")!=std::string::npos);
 assert(defaults.find("DestinationPriority=MissionFirst")!=std::string::npos);
 defaults="keep";word(136,1794606036);images=2;assert(!setup());
 images=1;assert(setup()==fixture&&defaults=="keep");
 assert(*(float*)(base+0x35010)==18&&*(double*)(base+0x35018)==0.25);
 ini[u"ArrivalDistance"]=u"14";ini[u"UpdateIntervalMs"]=u"500";
 Point out{};
 assert(activate(&out)==2&&out.x==12&&gpsCalls==0);
 hasMission=false;assert(select(&out)==1&&out.x==31);
 hasGPS=false;assert(activate(&out)==0);
 traffic();removed(nullptr,"lost");assert(fixes==1&&cruises==1);
 ini[u"CruiseWithoutDestination"]=u"False";ini[u"CruiseAfterDestinationRemoved"]=u"0";
 ini[u"TrafficCorrections"]=u"0";ini[u"ToggleAutopilot"]=u"j";
 ini[u"RetargetDistance"]=u"30";ini[u"DestinationPriority"]=u"GPSFirst";
 assert(setup()==fixture&&base[0x35000]=='J'&&*(float*)(base+0x35004)==30);
 assert(*(float*)(base+0x35010)==14&&*(double*)(base+0x35018)==0.5);
 traffic();removed(nullptr,"lost");assert(fixes==1&&stops==1&&cruises==1);
 assert(activate(&out)==-1&&notices==1);
 hasGPS=hasMission=true;missionCalls=0;
 for(int i=0;i<100000;++i)assert(select(&out)==1);
 assert(missionCalls==0);
 marker.x=__builtin_nanf("");assert(select(&out)==2);
 ini[u"Enabled"]=u"false";assert(!setup());
 puts("Adapter mock tests passed");
}
