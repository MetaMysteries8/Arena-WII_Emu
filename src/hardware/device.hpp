#pragma once
#include "common.hpp"
namespace wii { class MmioDevice { public: virtual ~MmioDevice()=default; virtual u32 read(u32 address,unsigned size)=0; virtual void write(u32 address,u32 value,unsigned size)=0; }; }
