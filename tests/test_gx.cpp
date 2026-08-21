#include "test.hpp"
#include "gpu/gx.hpp"
using namespace wii;
namespace {
void cp(std::vector<u8>&f,u8 reg,u32 value){f.push_back(0x08);f.push_back(reg);for(int i=3;i>=0;i--)f.push_back(u8(value>>(i*8)));}
void vertex(std::vector<u8>&f,s16 x,s16 y,s16 z,u32 c){for(s16 n:{x,y,z}){f.push_back(u8(u16(n)>>8));f.push_back(u8(n));}for(int q=3;q>=0;q--)f.push_back(u8(c>>(q*8)));}
}
void t(){GxProcessor g;std::vector<u8>f;
 const u32 vcd=(1u<<9)|(1u<<13); // direct position, direct color0
 const u32 vat=1u|(3u<<1)|(1u<<13)|(5u<<14); // XYZ S16, RGBA8
 cp(f,0x50,vcd);cp(f,0x70,vat);
 f.insert(f.end(),{0x61,0x4f,0x10,0x20,0xff,0x61,0x50,0x20,0x30,0x00});
 f.insert(f.end(),{0x98,0,4});vertex(f,-100,-80,0,0xff0000ff);vertex(f,-100,80,0,0x00ff00ff);vertex(f,100,-80,0,0x0000ffff);vertex(f,100,80,0,0xffffffff);
 f.insert(f.end(),{0xb0,0,3});vertex(f,-150,0,0,0xffffffff);vertex(f,0,-120,0,0xffffffff);vertex(f,150,0,0,0xffffffff);
 f.insert(f.end(),{0xb8,0,1});vertex(f,0,0,0,0xffffffff);
 g.push(f);CHECK(g.cp_register(0x50)==vcd);CHECK(g.stats().draw_calls==3);CHECK(g.stats().vertices==8);CHECK(g.stats().triangles==2);CHECK(g.stats().lines==2);CHECK(g.stats().points==1);CHECK(g.framebuffer()[240*640+320]!=0x102030ff);g.save_ppm("gx_test.ppm");std::cout<<"GPU TEST: GX commands="<<g.stats().commands<<" draws=3 vertices=8 triangles=2 lines=2 points=1\n";}
int main(){return report("GX VCD/VAT and software primitives",t);}
