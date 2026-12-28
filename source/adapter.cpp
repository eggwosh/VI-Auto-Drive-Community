// Freestanding Windows x64 extension. All original RVAs are tied to one SHA-256.
#include "policy.hpp"
using B=unsigned char;
using U=unsigned;
using Q=unsigned long long;
using P=void*;
extern "C" B image[];
template<class T> T& at(U r){return *reinterpret_cast<T*>(image+r);}
template<class T> T fn(U r){return reinterpret_cast<T>(image+r);}
struct Options {
 U toggle;
 float threshold;
 bool first,gps,mission,cruise,after,traffic;
 float arrival;
 double interval;
 P modules[1024];
};
static_assert(__builtin_offsetof(Options,arrival)==16 && __builtin_offsetof(Options,interval)==24);
static Options& options(){return at<Options>(0x35000);}
struct Kernel {
 P handle;
 template<class T> T get(const char* name){
  return reinterpret_cast<T>(at<P(*)(P,const char*)>(0x170b0)(handle,name));
 }
};
struct File {
 W path[320];
 U prefix;
 void suffix(const W* s){
  U i=prefix;
  while(*s) path[i++]=*s++;
  path[i]=0;
 }
 void write(const char* content,U mode){
  P h=at<P(*)(const W*,U,U,P,U,U,P)>(0x17010)(path,0x40000000,1,nullptr,mode,128,nullptr);
  if(h==(P)-1) return;
  U n=0,written=0;
  while(content[n])++n;
  at<int(*)(P,const char*,U,U*,P)>(0x17028)(h,content,n,&written,nullptr);
  at<int(*)(P)>(0x17030)(h);
 }
};
using Read=int(*)(P,const void*,P,Q,Q*);
struct Module {
 B* base;
 Read read;
 U limit;
 bool copy(U pos,P dst,U n){
  return pos<=limit && n<=limit-pos && read((P)-1,base+pos,dst,n,nullptr);
 }
 bool matches(){
  U pe=0,stamp=0,size=0,debug[2],magic=0;
  unsigned short arch=0,kind=0;
  if(!copy(60,&pe,4)||pe>0xf00||!copy(pe,&magic,4)||magic!=0x4550||
     !copy(pe+4,&arch,2)||arch!=0x8664||!copy(pe+24,&kind,2)||kind!=0x20b||
     !copy(pe+8,&stamp,4)||stamp!=1794606036||!copy(pe+80,&size,4)||
     size<0xabbe8d0||!copy(pe+184,debug,8)||debug[1]>28*64||debug[0]>=size||
     debug[1]>size-debug[0])return false;
  limit=size;
  for(U i=0;i+28<=debug[1];i+=28){
   U entry[7],rsds;
   char path[512];
   if(!copy(debug[0]+i,entry,28)||entry[3]!=2||entry[4]<=24||entry[4]>536||
      !copy(entry[5],&rsds,4)||rsds!=0x53445352||
      !copy(entry[5]+24,path,entry[4]-24))continue;
   path[entry[4]-25]=0;
   if(profile(stamp,size,path))return true;
  }
  return false;
 }
};
static P discover(Kernel k){
 auto enumerate=k.get<int(*)(P,P*,U,U*)>("K32EnumProcessModules");
 auto read=k.get<Read>("ReadProcessMemory");
 auto &list=options().modules;
 U bytes=0;
 if(!enumerate||!read||!enumerate((P)-1,list,sizeof list,&bytes)||bytes>sizeof list)return nullptr;
 P result=nullptr;
 for(U i=0;i<bytes/sizeof(P);++i){
  Module mod{(B*)list[i],read,4096};
  if(!mod.matches())continue;
  if(result)return nullptr;
  result=list[i];
 }
 return result;
}
extern "C" P setup(){
 Kernel k{at<P(*)(const W*)>(0x170a8)(u"kernel32.dll")};
 if(!k.handle)return nullptr;
 auto get=k.get<U(*)(const W*,const W*,const W*,W*,U,const W*)>("GetPrivateProfileStringW");
 File f;
 U n=at<U(*)(P,W*,U)>(0x171c8)(image,f.path,290);
 if(!get||!n||n>=290)return nullptr;
 while(n&&f.path[n-1]!='\\'&&f.path[n-1]!='/')--n;
 if(!n)return nullptr;
 f.prefix=n;
 f.suffix(u"VIAutoDrive.ini");
 f.write(
 #include "defaults.inc"
 ,1); // CREATE_NEW, never truncate user settings
 W buf[40];
 auto setting=[&](const W* section,const W* name){
  buf[0]=0;
  if(get(section,name,u"",buf,40,f.path)>=39)buf[0]=0;
  return buf;
 };
 auto nav=[&](const W* name){return setting(u"Navigation",name);};
 auto &o=options();
 bool enabled=flag(setting(u"General",u"Enabled"),true);
 bool log=flag(setting(u"General",u"Diagnostics"),true);
 o.toggle=key(setting(u"Controls",u"ToggleAutopilot"));
 o.first=!same(nav(u"DestinationPriority"),u"GPSFirst");
 o.gps=flag(nav(u"FollowGPSWaypoints"),true);
 o.mission=flag(nav(u"FollowMissionWaypoints"),true);
 o.cruise=flag(nav(u"CruiseWithoutDestination"),true);
 o.after=flag(nav(u"CruiseAfterDestinationRemoved"),true);
 o.threshold=distanceSetting(nav(u"RetargetDistance"));
 o.arrival=number(nav(u"ArrivalDistance"),5,30,18);
 o.interval=number(setting(u"Performance",u"UpdateIntervalMs"),100,500,250)/1000.0;
 o.traffic=flag(setting(u"Compatibility",u"TrafficCorrections"),true);
 P game=enabled?discover(k):nullptr;
 if(log){
  f.suffix(u"VIAutoDrive.log");
  f.write(!enabled?"Disabled in INI.\r\n":game?
   "Update 03 - Brunex 1.1.0 - 1.0.2.1 image identified. See vise.log or ViceHook.log.\r\n":
   "No unique supported image. Check ViceHook build, PE stamp and CodeView record. Add-on inactive.\r\n",2);
 }
 return game;
}
struct Point{float x,y,z,w;};
extern "C" int selectRoute(Point* out){
 auto &o=options();
 auto gps=[&]{
  auto init=at<void(*)(Q)>(0x172f8);
  auto call=at<P(*)()>(0x172f0);
  init(0x3954a11bdfd4e440ULL);
  auto active=(U*)call();
  if(!active||!*active)return false;
  init(0x3c0878c4d64cf2f8ULL);
  auto p=(Point*)call();
  if(!p||!valid(p->x,p->y,p->z))return false;
  *out=*p;
  return true;
 };
 auto mission=[&]{
  Point p{};
  if(fn<int(*)(Point*)>(0x10f0)(&p)!=2||!valid(p.x,p.y,p.z))return false;
  *out=p;
  return true;
 };
 *out={};
 return choose(o.first,o.gps,o.mission,gps,mission);
}
extern "C" int activate(Point* out){
 int type=selectRoute(out);
 if(!type&&!options().cruise){
  B* host=at<B*>(0x23b78);
  if(host) (*reinterpret_cast<void(**)(P,const char*)>(host+0xc8))(
   *reinterpret_cast<P*>(host+0x28),"VI Auto Drive: no usable route. Cruise disabled.");
  return -1;
 }
 return type;
}
extern "C" void traffic(){if(options().traffic)fn<void(*)()>(0x1f80)();}
extern "C" void removed(P player,const char* msg){
 if(options().after)fn<void(*)(P,const char*)>(0x22c0)(player,msg);
 else fn<void(*)(const char*)>(0x1780)("VI Auto Drive: route lost. Control returned.");
}
