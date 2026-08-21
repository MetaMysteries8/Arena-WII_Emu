#pragma once
#include "memory/bus.hpp"
#include "cpu/ppc.hpp"
#include "core/scheduler.hpp"
#include "hardware/interrupts.hpp"
#include "hardware/vi.hpp"
#include "gpu/gx.hpp"
#include "loader/loader.hpp"
namespace wii {class System{Bus bus_;Scheduler scheduler_;InterruptController irq_;VideoInterface vi_;GxProcessor gx_;PpcInterpreter cpu_;public:System();LoadResult load(const std::filesystem::path&);u64 run(u64 instructions);Bus&bus(){return bus_;}PpcInterpreter&cpu(){return cpu_;}Scheduler&scheduler(){return scheduler_;}InterruptController&interrupts(){return irq_;}VideoInterface&vi(){return vi_;}GxProcessor&gx(){return gx_;}};}
