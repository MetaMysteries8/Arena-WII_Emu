#pragma once
#include "common.hpp"
#include <functional>
#include <queue>
#include <vector>
namespace wii { class Scheduler { struct Event{u64 at,seq;std::function<void()>fn;bool operator>(const Event&o)const{return at!=o.at?at>o.at:seq>o.seq;}};u64 now_=0,seq_=0;std::priority_queue<Event,std::vector<Event>,std::greater<Event>>q_; public:u64 now()const{return now_;}size_t pending()const{return q_.size();}void schedule(u64 delay,std::function<void()>);void advance(u64 cycles);void reset();}; }
