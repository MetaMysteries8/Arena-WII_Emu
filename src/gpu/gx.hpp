#pragma once
#include "hardware/device.hpp"
#include <array>
#include <deque>
#include <filesystem>
#include <optional>
#include <span>
#include <vector>
namespace wii {
struct GxStats { u64 commands=0, draw_calls=0, vertices=0, frames=0, triangles=0, lines=0, points=0; };
class GxProcessor final : public MmioDevice {
public:
 static constexpr unsigned WIDTH=640, HEIGHT=480;
private:
 struct Vertex { std::array<float,3> p{}; u32 color=0xffffffffu; };
 std::deque<u8> fifo_;
 std::array<u32,256> bp_{},cp_{};
 std::array<u32,4096> xf_{};
 std::array<u16,64> cp_mmio_{};
 std::vector<u32> fb_;
 GxStats stats_;
 bool parse();
 std::optional<size_t> vertex_size(unsigned format) const;
 Vertex decode_vertex(size_t& cursor,unsigned format) const;
 std::array<float,2> screen_position(const Vertex&) const;
 void triangle(const Vertex&,const Vertex&,const Vertex&);
 void line(const Vertex&,const Vertex&);
 void point(const Vertex&);
 void draw(u8 primitive,const std::vector<Vertex>&);
public:
 GxProcessor();
 u32 read(u32,unsigned) override;
 void write(u32,u32,unsigned) override;
 void push(std::span<const u8>);
 const GxStats& stats() const { return stats_; }
 const std::vector<u32>& framebuffer() const { return fb_; }
 u32 cp_register(unsigned index) const { return cp_.at(index); }
 u32 bp_register(unsigned index) const { return bp_.at(index); }
 void clear(u32 rgba);
 void save_ppm(const std::filesystem::path&) const;
};
}
