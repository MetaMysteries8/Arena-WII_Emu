#include "gpu/gx.hpp"
#include <algorithm>
#include <cmath>
#include <fstream>
namespace wii {
GxProcessor::GxProcessor():fb_(WIDTH*HEIGHT,0xff000000u){}
void GxProcessor::clear(u32 c){std::fill(fb_.begin(),fb_.end(),c);++stats_.frames;}
void GxProcessor::write(u32,u32 v,unsigned z){for(int i=int(z)-1;i>=0;--i)fifo_.push_back(u8(v>>(8*i)));while(parse()){} }
void GxProcessor::push(std::span<const u8>b){fifo_.insert(fifo_.end(),b.begin(),b.end());while(parse()){} }
static u32 peek32(const std::deque<u8>&q,size_t p){return u32(q[p])<<24|u32(q[p+1])<<16|u32(q[p+2])<<8|q[p+3];}
void GxProcessor::triangle(const std::array<float,2>&a,const std::array<float,2>&b,const std::array<float,2>&c,u32 ca,u32 cb,u32 cc){float minx=std::max(0.f,std::floor(std::min({a[0],b[0],c[0]}))),maxx=std::min(float(WIDTH-1),std::ceil(std::max({a[0],b[0],c[0]})));float miny=std::max(0.f,std::floor(std::min({a[1],b[1],c[1]}))),maxy=std::min(float(HEIGHT-1),std::ceil(std::max({a[1],b[1],c[1]})));auto edge=[](auto p,auto q,float x,float y){return (x-p[0])*(q[1]-p[1])-(y-p[1])*(q[0]-p[0]);};float area=edge(a,b,c[0],c[1]);if(area==0)return;
 for(int y=int(miny);y<=int(maxy);y++)for(int x=int(minx);x<=int(maxx);x++){float w0=edge(b,c,x+.5f,y+.5f)/area,w1=edge(c,a,x+.5f,y+.5f)/area,w2=edge(a,b,x+.5f,y+.5f)/area;if(w0>=0&&w1>=0&&w2>=0){u32 col=0;for(int sh:{24,16,8,0}){float v=w0*float((ca>>sh)&255)+w1*float((cb>>sh)&255)+w2*float((cc>>sh)&255);col|=u32(std::clamp(v,0.f,255.f))<<sh;}fb_[size_t(y)*WIDTH+size_t(x)]=col;}}}
bool GxProcessor::parse(){if(fifo_.empty())return false;u8 cmd=fifo_[0];size_t need=1;if(cmd==0x00)need=1;else if(cmd==0x08)need=6;else if(cmd==0x10){if(fifo_.size()<5)return false;need=5+4*size_t((u16(fifo_[1])<<8|fifo_[2])+1);}else if(cmd==0x61)need=5;else if((cmd&0x80)==0x80){if(fifo_.size()<3)return false;u16 n=u16(fifo_[1])<<8|fifo_[2];need=3+size_t(n)*12;}else {fifo_.pop_front();++stats_.commands;return true;}if(fifo_.size()<need)return false;
 if(cmd==0x08){cp_[fifo_[1]]=peek32(fifo_,2);}else if(cmd==0x10){u16 n=u16(fifo_[1])<<8|fifo_[2],addr=u16(fifo_[3])<<8|fifo_[4];for(unsigned i=0;i<=n&&addr+i<xf_.size();i++)xf_[addr+i]=peek32(fifo_,5+4*i);}else if(cmd==0x61){u32 v=peek32(fifo_,1);bp_[v>>24]=v&0xffffff;if((v>>24)==0x4f)clear(0xff000000u|((v&0xffffff)<<0));}else if((cmd&0x80)==0x80){u16 n=u16(fifo_[1])<<8|fifo_[2];struct V{std::array<float,2>p;u32 c;};std::vector<V>vs;for(unsigned i=0;i<n;i++){size_t k=3+i*12;s16 x=s16(u16(fifo_[k])<<8|fifo_[k+1]),y=s16(u16(fifo_[k+2])<<8|fifo_[k+3]);u32 c=peek32(fifo_,k+8);vs.push_back({{WIDTH*.5f+x,HEIGHT*.5f-y},c});}for(size_t i=2;i<vs.size();i+=3)triangle(vs[i-2].p,vs[i-1].p,vs[i].p,vs[i-2].c,vs[i-1].c,vs[i].c);++stats_.draw_calls;stats_.vertices+=n;}
 for(size_t i=0;i<need;i++)fifo_.pop_front();++stats_.commands;return !fifo_.empty();}
void GxProcessor::save_ppm(const std::filesystem::path&p)const{std::ofstream f(p,std::ios::binary);if(!f)throw Error("cannot write frame");f<<"P6\n"<<WIDTH<<" "<<HEIGHT<<"\n255\n";for(u32 c:fb_){char b[3]={char(c>>24),char(c>>16),char(c>>8)};f.write(b,3);}}
}
