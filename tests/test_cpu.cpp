#include "test.hpp"
#include "cpu/ppc.hpp"
#include <random>
using namespace wii;static u32 D(unsigned p,unsigned d,unsigned a,u16 im){return p<<26|d<<21|a<<16|im;}static u32 X(unsigned d,unsigned a,unsigned b,unsigned xo,bool rc=false){return 31u<<26|d<<21|a<<16|b<<11|xo<<1|rc;}
void t(){Bus b;PpcInterpreter c(b);u32 pc=0x80001000;c.reset(pc);auto emit=[&](u32 o){b.write32(pc,o);pc+=4;};emit(D(14,3,0,10));emit(D(14,4,0,7));emit(X(5,3,4,266,true));emit(X(6,4,3,40));emit(D(36,5,0,0x2000));emit(D(32,7,0,0x2000));emit(D(21,8,7,u16(8<<11|0<<6|31<<1)));emit(17u<<26);c.run(20);CHECK(c.state().gpr[5]==17);CHECK(c.state().gpr[6]==3);CHECK(c.state().gpr[7]==17);CHECK(c.state().gpr[8]==0x1100);CHECK(b.read32(0x2000)==17);CHECK((c.state().cr>>28)==4);
 std::mt19937 rng(12345);unsigned pass=0;for(unsigned i=0;i<2000;i++){u32 a=rng(),d=rng();Bus mb;PpcInterpreter p(mb);p.reset(0x80000000);p.state().gpr[3]=a;p.state().gpr[4]=d;mb.write32(0x80000000,X(5,3,4,266));p.step();CHECK(p.state().gpr[5]==a+d);++pass;}CHECK(pass==2000);std::cout<<"CPU TEST: "<<pass+8<<" checks passed\n";}
int main(){return report("PowerPC interpreter",t);}
