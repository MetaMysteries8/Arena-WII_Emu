#include "memory/bus.hpp"
#include <algorithm>
#include <sstream>
namespace wii {
Bus::Bus():mem1_(MEM1_SIZE),mem2_(MEM2_SIZE){}
MmioDevice* Bus::device(u32 a)const{auto it=mmio_.upper_bound(a);if(it==mmio_.begin())return nullptr;--it;return a<it->second.end?it->second.dev:nullptr;}
void Bus::map_mmio(u32 s,u32 n,MmioDevice&d){if(!n||u64(s)+n>0x100000000ULL)throw Error("invalid MMIO region");mmio_[s]={u32(s+n),&d};}
std::span<u8> Bus::translate(u32 a,size_t n){u32 p=a;
 if((a&0xE0000000u)==0x80000000u||(a&0xE0000000u)==0xC0000000u)p=a&0x1FFFFFFFu;
 if(p<MEM1_SIZE&&u64(p)+n<=MEM1_SIZE)return {mem1_.data()+p,n};
 if((a>=0x90000000u&&a<0x94000000u)||(a>=0xD0000000u&&a<0xD4000000u))p=0x10000000u+(a&0x03FFFFFFu);
 if(p>=0x10000000u&&u64(p-0x10000000u)+n<=MEM2_SIZE)return {mem2_.data()+(p-0x10000000u),n};
 std::ostringstream o;o<<"unmapped memory at 0x"<<std::hex<<a;throw Error(o.str());}
std::span<const u8> Bus::translate(u32 a,size_t n)const{return const_cast<Bus*>(this)->translate(a,n);}
u8 Bus::read8(u32 a)const{if(auto*d=device(a))return u8(d->read(a,1));return translate(a,1)[0];}
u16 Bus::read16(u32 a)const{if(a&1)throw Error("unaligned read16");if(auto*d=device(a))return u16(d->read(a,2));auto p=translate(a,2);return be16(p.data());}
u32 Bus::read32(u32 a)const{if(a&3)throw Error("unaligned read32");if(auto*d=device(a))return d->read(a,4);auto p=translate(a,4);return be32(p.data());}
u64 Bus::read64(u32 a)const{if(a&7)throw Error("unaligned read64");auto p=translate(a,8);return be64(p.data());}
void Bus::write8(u32 a,u8 v){if(auto*d=device(a)){d->write(a,v,1);return;}translate(a,1)[0]=v;}
void Bus::write16(u32 a,u16 v){if(a&1)throw Error("unaligned write16");if(auto*d=device(a)){d->write(a,v,2);return;}auto p=translate(a,2);p[0]=u8(v>>8);p[1]=u8(v);}
void Bus::write32(u32 a,u32 v){if(a&3)throw Error("unaligned write32");if(auto*d=device(a)){d->write(a,v,4);return;}auto p=translate(a,4);for(int i=0;i<4;i++)p[size_t(i)]=u8(v>>(24-8*i));}
void Bus::write64(u32 a,u64 v){if(a&7)throw Error("unaligned write64");auto p=translate(a,8);for(int i=0;i<8;i++)p[size_t(i)]=u8(v>>(56-8*i));}
void Bus::load(u32 a,std::span<const u8>s){auto d=translate(a,s.size());std::copy(s.begin(),s.end(),d.begin());}
void Bus::zero(u32 a,size_t n){auto d=translate(a,n);std::fill(d.begin(),d.end(),0);}
std::vector<u8> Bus::copy(u32 a,size_t n)const{auto s=translate(a,n);return {s.begin(),s.end()};}
}
