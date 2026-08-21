#include "cpu/ppc.hpp"
#include <bit>
#include <cmath>
#include <cstring>
#include <iomanip>
#include <limits>
#include <sstream>
namespace wii {
static s32 sx(u32 x,unsigned bits){return s32(x<<(32-bits))>>(32-bits);}
u32 PpcInterpreter::mask(unsigned mb,unsigned me){u32 m=0;for(unsigned i=0;i<32;i++)if(mb<=me?(i>=mb&&i<=me):(i>=mb||i<=me))m|=u32(1)<<(31-i);return m;}
void PpcInterpreter::set_cr0(u32 v){u32 nib=(s32(v)<0?8u:v?4u:2u)|(s_.xer>>31);s_.cr=(s_.cr&0x0FFFFFFFu)|(nib<<28);}
void PpcInterpreter::compare(unsigned f,u32 a,u32 b,bool sign){u32 n;if(sign)n=s32(a)<s32(b)?8u:s32(a)>s32(b)?4u:2u;else n=a<b?8u:a>b?4u:2u;n|=s_.xer>>31;unsigned sh=28-4*f;s_.cr=(s_.cr&~(0xFu<<sh))|(n<<sh);}
u32 PpcInterpreter::ea_d(u32 o)const{unsigned a=(o>>16)&31;return (a?s_.gpr[a]:0)+u32(sx(o&0xffff,16));}
u32 PpcInterpreter::ea_x(u32 o)const{unsigned a=(o>>16)&31,b=(o>>11)&31;return (a?s_.gpr[a]:0)+s_.gpr[b];}
bool PpcInterpreter::branch_condition(u32 bo,u32 bi){bool ctr_ok=true;if(!(bo&4)){--s_.ctr;ctr_ok=((s_.ctr!=0)^bool(bo&2));}bool cond_ok=(bo&16)||((((s_.cr>>(31-bi))&1)!=0)==bool(bo&8));return ctr_ok&&cond_ok;}
void PpcInterpreter::illegal(u32 o){std::ostringstream x;x<<"illegal/unimplemented instruction PC=0x"<<std::hex<<s_.pc<<" opcode=0x"<<o<<" primary="<<std::dec<<(o>>26);s_.halted=true;s_.stop_reason=x.str();throw Error(x.str());}
void PpcInterpreter::reset(u32 e){s_=PpcState{};s_.pc=e;s_.msr=0x40;}
void PpcInterpreter::execute19(u32 o){unsigned xo=(o>>1)&1023,bo=(o>>21)&31,bi=(o>>16)&31;bool lk=o&1;u32 next=s_.pc+4;
 if(xo==16||xo==528){u32 target=(xo==16?s_.lr:s_.ctr)&~3u;if(branch_condition(bo,bi))next=target;if(lk)s_.lr=s_.pc+4;s_.pc=next;return;}
 unsigned bt=(o>>21)&31,ba=(o>>16)&31,bb=(o>>11)&31;auto bit=[&](unsigned n){return (s_.cr>>(31-n))&1u;};u32 v;
 switch(xo){case 33:v=!(bit(ba)|bit(bb));break;case 129:v=bit(ba)&!bit(bb);break;case 193:v=bit(ba)^bit(bb);break;case 225:v=!(bit(ba)&bit(bb));break;case 257:v=bit(ba)&bit(bb);break;case 289:v=!(bit(ba)^bit(bb));break;case 417:v=bit(ba)|!bit(bb);break;case 449:v=bit(ba)|bit(bb);break;default:illegal(o);return;}u32 m=u32(1)<<(31-bt);s_.cr=(s_.cr&~m)|(v?m:0);s_.pc+=4;}
void PpcInterpreter::execute31(u32 o){unsigned d=(o>>21)&31,a=(o>>16)&31,b=(o>>11)&31,xo=(o>>1)&1023;bool rc=o&1;u32 r=0,ea;bool write=true;
 switch(xo){
 case 0:compare(d>>2,s_.gpr[a],s_.gpr[b],true);write=false;break;case 32:compare(d>>2,s_.gpr[a],s_.gpr[b],false);write=false;break;
 case 266:r=s_.gpr[a]+s_.gpr[b];break;case 40:r=s_.gpr[b]-s_.gpr[a];break;case 8:r=~s_.gpr[a]+s_.gpr[b]+1;break;
 case 10:{u64 q=u64(s_.gpr[a])+s_.gpr[b];r=u32(q);s_.xer=(s_.xer&~0x20000000u)|(q>>32?0x20000000u:0);break;}
 case 235:r=u32(s64(s32(s_.gpr[a]))*s32(s_.gpr[b]));break;case 75:r=u32((s64(s32(s_.gpr[a]))*s32(s_.gpr[b]))>>32);break;case 11:r=u32((u64(s_.gpr[a])*s_.gpr[b])>>32);break;
 case 491:r=(s_.gpr[b]==0||(s_.gpr[a]==0x80000000u&&s_.gpr[b]==0xffffffffu))?0:u32(s32(s_.gpr[a])/s32(s_.gpr[b]));break;case 459:r=s_.gpr[b]?s_.gpr[a]/s_.gpr[b]:0;break;
 case 28:r=s_.gpr[a]&s_.gpr[b];break;case 60:r=s_.gpr[a]&~s_.gpr[b];break;case 444:r=s_.gpr[a]|s_.gpr[b];break;case 412:r=s_.gpr[a]|~s_.gpr[b];break;case 316:r=s_.gpr[a]^s_.gpr[b];break;case 476:r=~(s_.gpr[a]&s_.gpr[b]);break;case 124:r=~(s_.gpr[a]|s_.gpr[b]);break;
 case 24:r=s_.gpr[a]<<(s_.gpr[b]&63);if(s_.gpr[b]&32)r=0;break;case 536:r=s_.gpr[a]>>(s_.gpr[b]&63);if(s_.gpr[b]&32)r=0;break;case 792:r=u32(s32(s_.gpr[a])>>(s_.gpr[b]&31));break;case 824:r=u32(s32(s_.gpr[a])>>b);break;case 26:r=std::countl_zero(s_.gpr[a]);break;case 922:r=u32(s32(s16(s_.gpr[a])));break;case 954:r=u32(s32(s8(s_.gpr[a])));break;
 case 339:{unsigned spr=((o>>16)&0x1f)<<5|((o>>11)&0x1f);r=spr==8?s_.lr:spr==9?s_.ctr:spr==1?s_.xer:spr==268?u32(s_.tb):spr==269?u32(s_.tb>>32):0;break;}
 case 467:{unsigned spr=((o>>16)&0x1f)<<5|((o>>11)&0x1f);u32 v=s_.gpr[d];if(spr==8)s_.lr=v;else if(spr==9)s_.ctr=v;else if(spr==1)s_.xer=v;write=false;break;}
 case 19:r=s_.cr;break;case 144:{u32 crm=(o>>12)&255;for(unsigned i=0;i<8;i++)if(crm&(0x80>>i)){u32 m=0xFu<<(28-4*i);s_.cr=(s_.cr&~m)|(s_.gpr[d]&m);}write=false;break;}
 case 23:ea=ea_x(o);r=bus_.read32(ea);break;case 87:ea=ea_x(o);r=bus_.read8(ea);break;case 279:ea=ea_x(o);r=bus_.read16(ea);break;case 343:ea=ea_x(o);r=u32(s32(s16(bus_.read16(ea))));break;
 case 151:bus_.write32(ea_x(o),s_.gpr[d]);write=false;break;case 215:bus_.write8(ea_x(o),u8(s_.gpr[d]));write=false;break;case 407:bus_.write16(ea_x(o),u16(s_.gpr[d]));write=false;break;
 case 598:write=false;break;default:illegal(o);return;}
 if(write)s_.gpr[d]=r;if(rc&&write)set_cr0(r);s_.pc+=4;}
void PpcInterpreter::execute_fp(u32 o,bool ps){unsigned d=(o>>21)&31,a=(o>>16)&31,b=(o>>11)&31,c=(o>>6)&31,xo=(o>>1)&31;bool rc=o&1;auto calc=[&](unsigned lane){double x=s_.fpr[a][lane],y=s_.fpr[b][lane],z=s_.fpr[c][lane];switch(xo){case 18:return x/y;case 20:return x-y;case 21:return x+y;case 25:return x*z;case 28:return x*z+y;case 29:return x*z+y;case 30:return x*z-y;case 31:return x*z-y;default:illegal(o);return 0.0;}};
 if(((o>>1)&1023)==32){double x=s_.fpr[a][0],y=s_.fpr[b][0];u32 n=std::isnan(x)||std::isnan(y)?1u:x<y?8u:x>y?4u:2u;unsigned f=d>>2,sh=28-4*f;s_.cr=(s_.cr&~(0xFu<<sh))|(n<<sh);s_.pc+=4;return;}
 s_.fpr[d][0]=calc(0);s_.fpr[d][1]=ps?calc(1):s_.fpr[d][0];if(rc){u32 n=std::isnan(s_.fpr[d][0])?1u:s_.fpr[d][0]<0?8u:s_.fpr[d][0]>0?4u:2u;s_.cr=(s_.cr&0x0fffffff)|(n<<28);}s_.pc+=4;}
void PpcInterpreter::step(){if(s_.halted)return;u32 o=bus_.read32(s_.pc),p=o>>26,d=(o>>21)&31,a=(o>>16)&31;u32 n=s_.pc+4,r,ea;
 switch(p){case 4:execute_fp(o,true);return;case 7:s_.gpr[d]=u32(s32(s_.gpr[a])*sx(o&0xffff,16));break;case 8:s_.gpr[d]=u32(sx(o&0xffff,16)-s32(s_.gpr[a]));break;case 10:compare(d>>2,s_.gpr[a],o&0xffff,false);break;case 11:compare(d>>2,s_.gpr[a],u32(sx(o&0xffff,16)),true);break;case 12:s_.gpr[d]=s_.gpr[a]+u32(sx(o&0xffff,16));break;case 14:s_.gpr[d]=(a?s_.gpr[a]:0)+u32(sx(o&0xffff,16));break;case 15:s_.gpr[d]=(a?s_.gpr[a]:0)+u32(sx(o&0xffff,16)<<16);break;
 case 16:{u32 bo=(o>>21)&31,bi=(o>>16)&31;u32 bd=u32(sx(o&0xfffc,16));if(branch_condition(bo,bi))n=(o&2?0:s_.pc)+bd;if(o&1)s_.lr=s_.pc+4;break;}case 17:s_.halted=true;s_.stop_reason="system call";break;case 18:{u32 li=u32(sx(o&0x03fffffc,26));n=(o&2?0:s_.pc)+li;if(o&1)s_.lr=s_.pc+4;break;}case 19:execute19(o);return;
 case 20:{unsigned sh=(o>>11)&31,mb=(o>>6)&31,me=(o>>1)&31;u32 m=mask(mb,me),v=std::rotl(s_.gpr[a],int(sh));s_.gpr[d]=(s_.gpr[d]&~m)|(v&m);if(o&1)set_cr0(s_.gpr[d]);break;}case 21:{u32 v=std::rotl(s_.gpr[a],int((o>>11)&31))&mask((o>>6)&31,(o>>1)&31);s_.gpr[d]=v;if(o&1)set_cr0(v);break;}
 case 24:s_.gpr[a]=s_.gpr[d]|(o&0xffff);break;case 25:s_.gpr[a]=s_.gpr[d]|((o&0xffff)<<16);break;case 26:s_.gpr[a]=s_.gpr[d]^(o&0xffff);break;case 27:s_.gpr[a]=s_.gpr[d]^((o&0xffff)<<16);break;case 28:s_.gpr[a]=s_.gpr[d]&(o&0xffff);set_cr0(s_.gpr[a]);break;case 29:s_.gpr[a]=s_.gpr[d]&((o&0xffff)<<16);set_cr0(s_.gpr[a]);break;case 31:execute31(o);return;
 case 32:ea=ea_d(o);s_.gpr[d]=bus_.read32(ea);break;case 33:ea=ea_d(o);s_.gpr[d]=bus_.read32(ea);s_.gpr[a]=ea;break;case 34:s_.gpr[d]=bus_.read8(ea_d(o));break;case 36:bus_.write32(ea_d(o),s_.gpr[d]);break;case 37:ea=ea_d(o);bus_.write32(ea,s_.gpr[d]);s_.gpr[a]=ea;break;case 38:bus_.write8(ea_d(o),u8(s_.gpr[d]));break;case 40:s_.gpr[d]=bus_.read16(ea_d(o));break;case 42:s_.gpr[d]=u32(s32(s16(bus_.read16(ea_d(o)))));break;case 44:bus_.write16(ea_d(o),u16(s_.gpr[d]));break;
 case 48:{u32 x=bus_.read32(ea_d(o));float f;std::memcpy(&f,&x,4);s_.fpr[d][0]=f;s_.fpr[d][1]=f;break;}case 50:{u64 x=bus_.read64(ea_d(o));double f;std::memcpy(&f,&x,8);s_.fpr[d][0]=f;break;}case 52:{float f=float(s_.fpr[d][0]);u32 x;std::memcpy(&x,&f,4);bus_.write32(ea_d(o),x);break;}case 54:{u64 x;std::memcpy(&x,&s_.fpr[d][0],8);bus_.write64(ea_d(o),x);break;}case 59:case 63:execute_fp(o,false);return;default:illegal(o);return;}s_.pc=n;s_.tb++;if(s_.decrementer>std::numeric_limits<s32>::min())--s_.decrementer;}
u64 PpcInterpreter::run(u64 max){u64 i=0;while(i<max&&!s_.halted){step();++i;}return i;}
std::string PpcInterpreter::disassemble(u32 o,u32 pc){std::ostringstream s;s<<std::hex<<std::setfill('0')<<std::setw(8)<<pc<<": "<<std::setw(8)<<o<<"  ";static const char* names[64]{};unsigned p=o>>26;if(p==14)s<<"addi";else if(p==15)s<<"addis";else if(p==18)s<<"b";else if(p==32)s<<"lwz";else if(p==36)s<<"stw";else if(p==31)s<<"op31/"<<std::dec<<((o>>1)&1023);else s<<"op/"<<std::dec<<p;return s.str();}
}
