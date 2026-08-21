#pragma once
#include "common.hpp"
#include "memory/bus.hpp"
#include <array>
#include <string>
namespace wii {
struct PpcState {
 std::array<u32,32> gpr{}; std::array<std::array<double,2>,32> fpr{};
 u32 pc=0,lr=0,ctr=0,cr=0,xer=0,msr=0,fpscr=0; u64 tb=0; s32 decrementer=0;
 bool halted=false; std::string stop_reason;
};
class PpcInterpreter {
 Bus& bus_; PpcState s_;
 static u32 mask(unsigned mb,unsigned me); void set_cr0(u32 value); void compare(unsigned field,u32 a,u32 b,bool sign);
 u32 ea_d(u32 op)const; u32 ea_x(u32 op)const; bool branch_condition(u32 bo,u32 bi);
 void illegal(u32 op); void execute31(u32); void execute19(u32); void execute_fp(u32,bool paired);
public:
 explicit PpcInterpreter(Bus&b):bus_(b){} PpcState&state(){return s_;}const PpcState&state()const{return s_;}
 void reset(u32 entry); void step(); u64 run(u64 max_instructions); static std::string disassemble(u32 op,u32 pc);
}; }
