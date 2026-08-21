#pragma once
#include "hardware/device.hpp"
#include "hardware/interrupts.hpp"
#include "core/scheduler.hpp"
#include <array>
namespace wii {class VideoInterface:public MmioDevice{InterruptController&irq_;Scheduler&sched_;std::array<u16,64>regs_{};u64 frames_=0;u64 frame_cycles_=810000;void tick();public:VideoInterface(InterruptController&i,Scheduler&s):irq_(i),sched_(s){}void start();u64 frames()const{return frames_;}u32 read(u32,unsigned)override;void write(u32,u32,unsigned)override;};}
