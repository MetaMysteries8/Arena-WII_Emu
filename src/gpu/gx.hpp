#pragma once
#include "hardware/device.hpp"
#include <array>
#include <deque>
#include <filesystem>
#include <span>
#include <vector>
namespace wii {struct GxStats{u64 commands=0,draw_calls=0,vertices=0,frames=0;};class GxProcessor:public MmioDevice{public:static constexpr unsigned WIDTH=640,HEIGHT=480;private:std::deque<u8>fifo_;std::array<u32,256>bp_{},cp_{};std::array<u32,4096>xf_{};std::vector<u32>fb_;GxStats stats_;bool parse();void triangle(const std::array<float,2>&,const std::array<float,2>&,const std::array<float,2>&,u32,u32,u32);public:GxProcessor();u32 read(u32,unsigned)override{return 0;}void write(u32,u32,unsigned)override;void push(std::span<const u8>);const GxStats&stats()const{return stats_;}const std::vector<u32>&framebuffer()const{return fb_;}void clear(u32 rgba);void save_ppm(const std::filesystem::path&)const;};}
