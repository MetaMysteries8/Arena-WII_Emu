#include "core/scheduler.hpp"
namespace wii {void Scheduler::schedule(u64 d,std::function<void()>f){q_.push({now_+d,seq_++,std::move(f)});}void Scheduler::advance(u64 c){u64 end=now_+c;while(!q_.empty()&&q_.top().at<=end){auto e=q_.top();q_.pop();now_=e.at;e.fn();}now_=end;}void Scheduler::reset(){now_=seq_=0;q_={};}}
