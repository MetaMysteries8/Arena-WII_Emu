#pragma once
#include "common.hpp"
namespace wii {enum class Irq:u32{VI=1u<<8,DSP=1u<<7,IPC=1u<<30,DI=1u<<2,AI=1u<<6};class InterruptController{u32 cause_=0,mask_=0xffffffffu;public:void raise(Irq i){cause_|=u32(i);}void clear(Irq i){cause_&=~u32(i);}bool pending()const{return (cause_&mask_)!=0;}u32 cause()const{return cause_;}u32 mask()const{return mask_;}void set_mask(u32 m){mask_=m;}};}
