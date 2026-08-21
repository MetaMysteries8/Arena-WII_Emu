#include "test.hpp"
#include "core/system.hpp"
using namespace wii;
void t(){
 {System s;auto r=s.load("homebrew/bin/cpu_mailbox.dol");CHECK(r.entry==0x80004000);CHECK(s.run(100)==9);CHECK(s.bus().read32(0x80003000)==378);}
 {System s;s.load("homebrew/bin/memory_alias.dol");CHECK(s.run(100)==12);CHECK(s.bus().read32(0x80003000)==0xdecafbadu);}
 {System s;s.load("homebrew/bin/gx_showcase.dol");CHECK(s.run(1000)==93);CHECK(s.gx().stats().draw_calls==2);CHECK(s.gx().stats().vertices==9);CHECK(s.gx().stats().triangles==2);CHECK(s.gx().stats().lines==4);}
 std::cout<<"HOMEBREW TEST: 3 DOLs executed; mailbox, aliases, GX strip/lines verified\n";
}
int main(){return report("bundled synthetic homebrew",t);}
