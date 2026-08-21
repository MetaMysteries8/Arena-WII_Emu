#include "loader/loader.hpp"
namespace wii {
LoadResult load_elf(Bus&bus,std::span<const u8>b){if(b.size()<52||b[4]!=1||b[5]!=2)throw Error("ELF must be 32-bit big-endian");if(be16(b.data()+18)!=20)throw Error("ELF is not PowerPC");u32 phoff=be32(b.data()+28);u16 entsz=be16(b.data()+42),count=be16(b.data()+44);if(entsz<32||u64(phoff)+u64(entsz)*count>b.size())throw Error("ELF program table invalid");LoadResult r;r.entry=be32(b.data()+24);
 for(unsigned i=0;i<count;i++){auto p=b.data()+phoff+size_t(i)*entsz;if(be32(p)!=1)continue;u32 off=be32(p+4),vaddr=be32(p+8),filesz=be32(p+16),memsz=be32(p+20),flags=be32(p+24);if(filesz>memsz||u64(off)+filesz>b.size())throw Error("ELF segment invalid");bus.load(vaddr,b.subspan(off,filesz));if(memsz>filesz)bus.zero(vaddr+filesz,memsz-filesz);r.loaded_bytes+=memsz;if(flags&1)++r.text_sections;else ++r.data_sections;}if(!r.entry)throw Error("ELF has null entry point");return r;}
}
