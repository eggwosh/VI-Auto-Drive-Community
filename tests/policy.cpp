#include <initializer_list>
#include <cassert>
#include "../source/policy.hpp"
int main(){
 assert(flag(u"TRue",false) && !flag(u"0",true) && flag(u"wrong",true));
 assert(distanceSetting(u"5")==5 && distanceSetting(u"100")==100);
 for(auto s : {u"4",u"-2",u"101",u"9x",u"",u"9999999999"}) assert(distanceSetting(s)==25);
 assert(key(u"b")=='B' && key(u"W")=='N' && key(u"AB")=='N');
 for(int i=0;i<32;++i){
  bool mf=i&1, gps=i&2, mission=i&4, g=i&8, m=i&16;
  int gc=0,mc=0;
  int r=choose(mf,gps,mission,[&]{++gc;return g;},[&]{++mc;return m;});
  assert(r==((mission&&m&&(mf||!gps||!g))?2:gps&&g?1:0));
  assert(gc==(gps&&!(mf&&mission&&m)) && mc==(mission&&!(!mf&&gps&&g)));
 }
 assert(profile(1794606036,0xb000000,"D:\\build\\game_scarlett_master.pdb"));
 assert(!profile(1794606035,0xb000000,"game_scarlett_master.pdb"));
 assert(!profile(1794606036,0x1000,"game_scarlett_master.pdb"));
 assert(!profile(1794606036,0xb000000,"other_game_scarlett_master.pdb"));
 assert(valid(1,2,3)&&!valid(__builtin_nanf(""),2,3)&&!valid(0,0,0)&&!valid(2,3,20001));
}
