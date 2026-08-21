#include "test.hpp"
#include "memory/bus.hpp"
using namespace wii;void t(){Bus b;b.write32(0x80001000,0x12345678);CHECK(b.read8(0x1000)==0x12);CHECK(b.read16(0xC0001002)==0x5678);b.write64(0x90000100,0x0123456789abcdefULL);CHECK(b.read64(0xD0000100)==0x0123456789abcdefULL);bool bad=false;try{b.read32(3);}catch(const Error&){bad=true;}CHECK(bad);}int main(){return report("bus aliases/endian/alignment",t);}
