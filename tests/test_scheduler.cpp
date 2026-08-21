#include "test.hpp"
#include "core/scheduler.hpp"
#include "hardware/interrupts.hpp"
using namespace wii;void t(){Scheduler s;int n=0;s.schedule(20,[&]{n=2;});s.schedule(10,[&]{n=1;});s.advance(10);CHECK(n==1);s.advance(10);CHECK(n==2);InterruptController i;i.raise(Irq::VI);CHECK(i.pending());i.clear(Irq::VI);CHECK(!i.pending());}int main(){return report("deterministic scheduler/IRQ",t);}
