#include "test.hpp"
#include "core/system.hpp"
using namespace wii;void t(){System s;s.bus().write32(0x80004000,14u<<26|3u<<21|42);s.bus().write32(0x80004004,36u<<26|3u<<21|0x3000);s.bus().write32(0x80004008,17u<<26);s.cpu().reset(0x80004000);CHECK(s.run(10)==3);CHECK(s.bus().read32(0x3000)==42);s.scheduler().advance(810000);CHECK(s.vi().frames()>=1);CHECK(s.interrupts().pending());std::cout<<"SYSTEM TEST: mailbox=42, VI IRQ delivered\n";}int main(){return report("integrated emulation",t);}
