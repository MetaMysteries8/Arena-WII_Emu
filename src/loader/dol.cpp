#include "loader/loader.hpp"
#include <fstream>
namespace wii {
std::vector<u8> read_binary(const std::filesystem::path&p){std::ifstream f(p,std::ios::binary|std::ios::ate);if(!f)throw Error("cannot open "+p.string());auto n=f.tellg();if(n<0||n>std::streamoff(512ULL*1024*1024))throw Error("invalid/oversized executable");std::vector<u8>b(static_cast<size_t>(n), u8{});f.seekg(0);f.read(reinterpret_cast<char*>(b.data()),n);if(!f)throw Error("failed reading executable");return b;}
LoadResult load_dol(Bus&bus,std::span<const u8>b){if(b.size()<0x100)throw Error("DOL header truncated");LoadResult r;
 auto word=[&](size_t o){return be32(b.data()+o);};
 for(unsigned i=0;i<18;i++){size_t oo=(i<7?0x00:0x1c)+4*(i<7?i:i-7),ao=(i<7?0x48:0x64)+4*(i<7?i:i-7),so=(i<7?0x90:0xac)+4*(i<7?i:i-7);u32 off=word(oo),addr=word(ao),size=word(so);if(!size)continue;if(off<0x100||u64(off)+size>b.size())throw Error("DOL section outside file");bus.load(addr,b.subspan(off,size));r.loaded_bytes+=size;if(i<7)++r.text_sections;else ++r.data_sections;}
 u32 bss=word(0xd8),bsz=word(0xdc);if(bsz){bus.zero(bss,bsz);r.loaded_bytes+=bsz;}r.entry=word(0xe0);if(!r.entry)throw Error("DOL has null entry point");return r;}
LoadResult load_executable(Bus&bus,const std::filesystem::path&p){auto b=read_binary(p);if(b.size()>=4&&b[0]==0x7f&&b[1]=='E'&&b[2]=='L'&&b[3]=='F')return load_elf(bus,b);return load_dol(bus,b);}
}
