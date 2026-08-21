#pragma once
#include <cstdint>
#include <stdexcept>
#include <string>
namespace wii {
using u8=std::uint8_t; using u16=std::uint16_t; using u32=std::uint32_t; using u64=std::uint64_t;
using s8=std::int8_t; using s16=std::int16_t; using s32=std::int32_t; using s64=std::int64_t;
struct Error:std::runtime_error { using runtime_error::runtime_error; };
inline u16 be16(const u8*p){return u16(u16(p[0])<<8|p[1]);}
inline u32 be32(const u8*p){return u32(u32(p[0])<<24|u32(p[1])<<16|u32(p[2])<<8|p[3]);}
inline u64 be64(const u8*p){return (u64(be32(p))<<32)|be32(p+4);}
}
