#include "gpu/gx.hpp"
#include <algorithm>
#include <bit>
#include <cmath>
#include <cstring>
#include <fstream>
namespace wii {
namespace {
u16 q16(const std::deque<u8>&q,size_t p){return u16(u16(q[p])<<8|q[p+1]);}
u32 q32(const std::deque<u8>&q,size_t p){return u32(q[p])<<24|u32(q[p+1])<<16|u32(q[p+2])<<8|q[p+3];}
float bits_float(u32 v){float f;std::memcpy(&f,&v,sizeof(f));return f;}
size_t scalar_size(unsigned type){return type<=1?1:type<=3?2:4;}
size_t color_size(unsigned type){static constexpr size_t sizes[6]={2,3,4,2,3,4};return type<6?sizes[type]:4;}
u32 decode_color(const std::deque<u8>&q,size_t&p,unsigned type){u32 c=0xffffffffu;if(type==0){u16 v=q16(q,p);p+=2;c=u32((v>>11)&31)*255/31<<24|u32((v>>5)&63)*255/63<<16|u32(v&31)*255/31<<8|0xff;}else if(type==1){c=u32(q[p])<<24|u32(q[p+1])<<16|u32(q[p+2])<<8|0xff;p+=3;}else if(type==2){c=q32(q,p)|0xff;p+=4;}else if(type==3){u16 v=q16(q,p);p+=2;c=u32((v>>12)&15)*17<<24|u32((v>>8)&15)*17<<16|u32((v>>4)&15)*17<<8|u32(v&15)*17;}else if(type==4){u32 v=u32(q[p])<<16|u32(q[p+1])<<8|q[p+2];p+=3;c=((v>>18)&63)*255/63<<24|((v>>12)&63)*255/63<<16|((v>>6)&63)*255/63<<8|(v&63)*255/63;}else {c=q32(q,p);p+=4;}return c;}
float decode_number(const std::deque<u8>&q,size_t&p,unsigned type,unsigned frac){float v=0;if(type==0)v=q[p++];else if(type==1)v=s8(q[p++]);else if(type==2){v=q16(q,p);p+=2;}else if(type==3){v=s16(q16(q,p));p+=2;}else {u32 x=q32(q,p);p+=4;v=bits_float(x);}return type==4?v:std::ldexp(v,-int(frac));}
}
GxProcessor::GxProcessor():fb_(WIDTH*HEIGHT,0x000000ffu){}
void GxProcessor::clear(u32 c){std::fill(fb_.begin(),fb_.end(),c);++stats_.frames;}
u32 GxProcessor::read(u32 address,unsigned size){if(address>=0xCC008000u)return 0;size_t i=((address-0xCC000000u)&0x7fu)/2;if(i==0){u16 status=cp_mmio_[0];if(fifo_.empty())status|=0x0c;return status;}if(size==2)return cp_mmio_.at(i);if(size==4)return u32(cp_mmio_.at(i))<<16|cp_mmio_.at(i+1);return 0;}
void GxProcessor::write(u32 address,u32 v,unsigned z){if(address<0xCC008000u){size_t i=((address-0xCC000000u)&0x7fu)/2;if(z==2)cp_mmio_.at(i)=u16(v);else if(z==4){cp_mmio_.at(i)=u16(v>>16);cp_mmio_.at(i+1)=u16(v);}if(i==2){if(v&1)cp_mmio_[0]&=u16(~1u);if(v&2)cp_mmio_[0]&=u16(~2u);}return;}for(int i=int(z)-1;i>=0;--i)fifo_.push_back(u8(v>>(8*i)));while(parse()){} }
void GxProcessor::push(std::span<const u8>b){fifo_.insert(fifo_.end(),b.begin(),b.end());while(parse()){} }
std::optional<size_t> GxProcessor::vertex_size(unsigned fmt)const{
 u32 lo=cp_[0x50+(fmt&7)],hi=cp_[0x60+(fmt&7)],vat0=cp_[0x70+(fmt&7)],vat1=cp_[0x80+(fmt&7)],vat2=cp_[0x90+(fmt&7)];
 if(lo==0&&hi==0)return 12; // Backward-compatible bootstrap format used by the original synthetic DOL.
 size_t n=std::popcount(lo&0x1ffu);auto attr=[&](unsigned desc,size_t direct)->bool{if(desc==0)return true;if(desc==1){n+=direct;return true;}return false;};
 unsigned pos=(lo>>9)&3,pos_type=(vat0>>1)&7,pos_count=(vat0&1)?3:2;if(pos_type>4||!attr(pos,pos_count*scalar_size(pos_type)))return std::nullopt;
 unsigned normal=(lo>>11)&3,nrm_type=(vat0>>10)&7;if(nrm_type>4||!attr(normal,3*scalar_size(nrm_type)))return std::nullopt;
 if(!attr((lo>>13)&3,color_size((vat0>>14)&7))||!attr((lo>>15)&3,color_size((vat0>>18)&7)))return std::nullopt;
 for(unsigned t=0;t<8;t++){unsigned desc=(hi>>(2*t))&3,type=0,count=2;if(t==0){type=(vat0>>22)&7;count=((vat0>>21)&1)+1;}else if(t<=3){unsigned shift=1+9*(t-1);type=(vat1>>(shift+1))&7;count=((vat1>>shift)&1)+1;}else {unsigned shift=t==4?27:5+9*(t-5);u32 reg=t==4?vat1:vat2;type=(reg>>(shift+1))&7;count=((reg>>shift)&1)+1;}if(type>4||!attr(desc,count*scalar_size(type)))return std::nullopt;}
 return n;
}
GxProcessor::Vertex GxProcessor::decode_vertex(size_t&p,unsigned fmt)const{
 Vertex v;u32 lo=cp_[0x50+(fmt&7)],hi=cp_[0x60+(fmt&7)],vat0=cp_[0x70+(fmt&7)],vat1=cp_[0x80+(fmt&7)],vat2=cp_[0x90+(fmt&7)];
 if(lo==0&&hi==0){v.p[0]=s16(q16(fifo_,p));v.p[1]=s16(q16(fifo_,p+2));v.p[2]=s16(q16(fifo_,p+4));v.color=q32(fifo_,p+8);p+=12;return v;}
 for(unsigned i=0;i<9;i++)if(lo&(1u<<i))++p;
 auto skip_index=[&](unsigned desc){if(desc>=2)p+=desc==2?1:2;};
 unsigned pos=(lo>>9)&3,pos_type=(vat0>>1)&7,pos_count=(vat0&1)?3:2,pos_frac=(vat0>>4)&31;
 if(pos==1)for(unsigned i=0;i<pos_count;i++)v.p[i]=decode_number(fifo_,p,pos_type,pos_frac);else skip_index(pos);
 unsigned normal=(lo>>11)&3,nrm_type=(vat0>>10)&7;if(normal==1)for(unsigned i=0;i<3;i++)decode_number(fifo_,p,nrm_type,0);else skip_index(normal);
 unsigned clr0=(lo>>13)&3;if(clr0==1)v.color=decode_color(fifo_,p,(vat0>>14)&7);else skip_index(clr0);
 unsigned clr1=(lo>>15)&3;if(clr1==1)decode_color(fifo_,p,(vat0>>18)&7);else skip_index(clr1);
 for(unsigned t=0;t<8;t++){unsigned desc=(hi>>(2*t))&3,type,frac,count;if(t==0){type=(vat0>>22)&7;frac=(vat0>>25)&31;count=((vat0>>21)&1)+1;}else if(t<=3){unsigned sh=9*(t-1);type=(vat1>>(sh+1))&7;frac=(vat1>>(sh+4))&31;count=((vat1>>sh)&1)+1;}else {unsigned sh=t==4?27:5+9*(t-5);u32 reg=t==4?vat1:vat2;type=(reg>>(sh+1))&7;frac=t==4?(vat2&31):((reg>>(sh+4))&31);count=((reg>>sh)&1)+1;}if(desc==1)for(unsigned i=0;i<count;i++)decode_number(fifo_,p,type,frac);else skip_index(desc);}
 return v;
}
std::array<float,2> GxProcessor::screen_position(const Vertex&v)const{
 float x=v.p[0],y=v.p[1];
 // XF position matrix 0 is a 3x4 matrix. Apply it once software has loaded a nonzero matrix.
 if(xf_[0]||xf_[1]||xf_[2]||xf_[3]){float ox=x,oy=y,oz=v.p[2];x=bits_float(xf_[0])*ox+bits_float(xf_[1])*oy+bits_float(xf_[2])*oz+bits_float(xf_[3]);y=bits_float(xf_[4])*ox+bits_float(xf_[5])*oy+bits_float(xf_[6])*oz+bits_float(xf_[7]);}
 return {float(WIDTH)*.5f+x,float(HEIGHT)*.5f-y};
}
void GxProcessor::triangle(const Vertex&va,const Vertex&vb,const Vertex&vc){auto a=screen_position(va),b=screen_position(vb),c=screen_position(vc);float minx=std::max(0.f,std::floor(std::min({a[0],b[0],c[0]}))),maxx=std::min(float(WIDTH-1),std::ceil(std::max({a[0],b[0],c[0]}))),miny=std::max(0.f,std::floor(std::min({a[1],b[1],c[1]}))),maxy=std::min(float(HEIGHT-1),std::ceil(std::max({a[1],b[1],c[1]})));auto edge=[](auto q,auto r,float x,float y){return (x-q[0])*(r[1]-q[1])-(y-q[1])*(r[0]-q[0]);};float area=edge(a,b,c[0],c[1]);if(area==0)return;for(int y=int(miny);y<=int(maxy);y++)for(int x=int(minx);x<=int(maxx);x++){float fx=float(x)+.5f,fy=float(y)+.5f,w0=edge(b,c,fx,fy)/area,w1=edge(c,a,fx,fy)/area,w2=edge(a,b,fx,fy)/area;if((w0>=0&&w1>=0&&w2>=0)||(w0<=0&&w1<=0&&w2<=0)){u32 col=0;for(int sh:{24,16,8,0}){float z=w0*float((va.color>>sh)&255)+w1*float((vb.color>>sh)&255)+w2*float((vc.color>>sh)&255);col|=u32(std::clamp(z,0.f,255.f))<<sh;}fb_[size_t(y)*WIDTH+size_t(x)]=col;}}++stats_.triangles;}
void GxProcessor::line(const Vertex&a,const Vertex&b){auto p=screen_position(a),q=screen_position(b);float dx=q[0]-p[0],dy=q[1]-p[1];int steps=int(std::ceil(std::max(std::abs(dx),std::abs(dy))));for(int i=0;i<=steps;i++){float t=steps?float(i)/float(steps):0,x=p[0]+dx*t,y=p[1]+dy*t;if(x>=0&&x<WIDTH&&y>=0&&y<HEIGHT)fb_[size_t(y)*WIDTH+size_t(x)]=a.color;}++stats_.lines;}
void GxProcessor::point(const Vertex&v){auto p=screen_position(v);if(p[0]>=0&&p[0]<WIDTH&&p[1]>=0&&p[1]<HEIGHT)fb_[size_t(p[1])*WIDTH+size_t(p[0])]=v.color;++stats_.points;}
void GxProcessor::draw(u8 primitive,const std::vector<Vertex>&v){switch(primitive&0xf8){case 0x80:for(size_t i=3;i<v.size();i+=4){triangle(v[i-3],v[i-2],v[i-1]);triangle(v[i-3],v[i-1],v[i]);}break;case 0x90:for(size_t i=2;i<v.size();i+=3)triangle(v[i-2],v[i-1],v[i]);break;case 0x98:for(size_t i=2;i<v.size();i++)i&1?triangle(v[i-1],v[i-2],v[i]):triangle(v[i-2],v[i-1],v[i]);break;case 0xa0:for(size_t i=2;i<v.size();i++)triangle(v[0],v[i-1],v[i]);break;case 0xa8:for(size_t i=1;i<v.size();i+=2)line(v[i-1],v[i]);break;case 0xb0:for(size_t i=1;i<v.size();i++)line(v[i-1],v[i]);break;case 0xb8:for(auto&x:v)point(x);break;default:break;}}
bool GxProcessor::parse(){if(fifo_.empty())return false;u8 cmd=fifo_[0];size_t need=1;if(cmd==0x00){}else if(cmd==0x08)need=6;else if(cmd==0x10){if(fifo_.size()<5)return false;need=5+4*size_t(q16(fifo_,1)+1);}else if(cmd==0x61)need=5;else if((cmd&0x80)==0x80){if(fifo_.size()<3)return false;auto stride=vertex_size(cmd&7);if(!stride)throw Error("GX unsupported indexed vertex attribute or VAT component type");need=3+size_t(q16(fifo_,1))* *stride;}else{fifo_.pop_front();++stats_.commands;return true;}if(fifo_.size()<need)return false;
 if(cmd==0x08)cp_[fifo_[1]]=q32(fifo_,2);else if(cmd==0x10){u16 n=q16(fifo_,1),addr=q16(fifo_,3);for(unsigned i=0;i<=n&&addr+i<xf_.size();i++)xf_[addr+i]=q32(fifo_,5+4*i);}else if(cmd==0x61){u32 v=q32(fifo_,1);bp_[v>>24]=v&0xffffff;if((v>>24)==0x4f){u32 ar=v&0xffff;u32 gb=bp_[0x50]&0xffff;clear(((ar>>8)&255)<<24|((gb>>8)&255)<<16|(gb&255)<<8|(ar&255));}}else if((cmd&0x80)==0x80){u16 n=q16(fifo_,1);size_t cursor=3;std::vector<Vertex> vertices;vertices.reserve(n);for(unsigned i=0;i<n;i++)vertices.push_back(decode_vertex(cursor,cmd&7));draw(cmd,vertices);++stats_.draw_calls;stats_.vertices+=n;}
 for(size_t i=0;i<need;i++)fifo_.pop_front();++stats_.commands;return !fifo_.empty();}
void GxProcessor::save_ppm(const std::filesystem::path&p)const{std::ofstream f(p,std::ios::binary);if(!f)throw Error("cannot write frame");f<<"P6\n"<<WIDTH<<" "<<HEIGHT<<"\n255\n";for(u32 c:fb_){char b[3]={char(c>>24),char(c>>16),char(c>>8)};f.write(b,3);}}
}
