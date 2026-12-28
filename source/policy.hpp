#pragma once
using W=char16_t;
inline unsigned upper(unsigned x){return x>='a'&&x<='z'?x-32:x;}
template<class T> bool same(const T* a,const T* b){
 while(*a && upper(*a)==upper(*b)){++a;++b;}
 return *a==*b;
}
inline bool flag(const W*s,bool fallback){
 if(same(s,u"true")||same(s,u"1")) return true;
 if(same(s,u"false")||same(s,u"0")) return false;
 return fallback;
}
inline unsigned key(const W*s){
 unsigned k=upper(*s);
 return k>='A'&&k<='Z'&&!s[1]&&k!='W'&&k!='A'&&k!='S'&&k!='D'?k:'N';
}
inline int number(const W*s,int low,int high,int fallback){
 int n=0;
 while(*s){
  if(*s<'0'||*s>'9'||n>high) return fallback;
  n=n*10+*s++-'0';
 }
 return n>=low&&n<=high?n:fallback;
}
inline bool profile(unsigned stamp,unsigned size,const char* path){
 const char* name=path;
 for(;*path;++path) if(*path=='/'||*path=='\\') name=path+1;
 return stamp==1794606036 && size>=0xabbe8d0 && same(name,"game_scarlett_master.pdb");
}
inline bool valid(float x,float y,float z){
 return __builtin_fabsf(x)<=20000 && __builtin_fabsf(y)<=20000 &&
        __builtin_fabsf(z)<=20000 && (x!=0||y!=0);
}
template<class G,class M> int choose(bool first,bool gps,bool mission,G g,M m){
 if(first&&mission&&m()) return 2;
 if(gps&&g()) return 1;
 return !first&&mission&&m()?2:0;
}

inline int distanceSetting(const W*s){return number(s,5,100,25);}
