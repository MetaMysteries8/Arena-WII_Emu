#pragma once
#include "common.hpp"
#include "hardware/device.hpp"
#include <span>
#include <vector>
#include <map>
namespace wii {
class Bus {
 std::vector<u8> mem1_,mem2_; struct Region{u32 end;MmioDevice*dev;}; std::map<u32,Region> mmio_;
 std::span<u8> translate(u32 address,size_t size); std::span<const u8> translate(u32 address,size_t size) const;
 MmioDevice* device(u32 address) const;
public:
 static constexpr u32 MEM1_SIZE=24*1024*1024, MEM2_SIZE=64*1024*1024;
 Bus(); void map_mmio(u32 start,u32 size,MmioDevice&);
 u8 read8(u32) const; u16 read16(u32) const; u32 read32(u32) const; u64 read64(u32) const;
 void write8(u32,u8); void write16(u32,u16); void write32(u32,u32); void write64(u32,u64);
 void load(u32,std::span<const u8>); void zero(u32,size_t); std::vector<u8> copy(u32,size_t) const;
}; }
