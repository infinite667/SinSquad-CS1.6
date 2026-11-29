#pragma once
// Standalone GoldSrc v10 asset preview. No engine entities, hooks or game state writes.
#include <vector>
#include <fstream>
#include <stdexcept>
#include <cmath>
#include <algorithm>
#include <cstring>
#include <cstdint>
#include <string>
#include <utility>
namespace ss_preview {
struct V { float x,y,z; };
struct Bone { float m[3][4]; int parent; };
struct Point { V p; float s,t; };
struct Tri { Point p[3]; int texture; };
struct Texture { int w,h; std::vector<unsigned char> rgb; };
struct Hitbox { V corners[8]; };
struct Model { std::vector<Bone> bones; std::vector<Hitbox> hitboxes; std::vector<Tri> tris; std::vector<Texture> textures; };
inline float clamp(float f,float lo,float hi){return f>=lo?(f<=hi?f:hi):lo;}
struct Reader {
 const std::vector<unsigned char>& b;
 void range(int64_t o,int64_t n) const { if(o<0||n<0||o>(int64_t)b.size()||n>(int64_t)b.size()-o) throw std::runtime_error("Invalid model offset"); }
 int32_t i(int64_t o)const{range(o,4);uint32_t v=(uint32_t)b[o]|((uint32_t)b[o+1]<<8)|((uint32_t)b[o+2]<<16)|((uint32_t)b[o+3]<<24);int32_t r;std::memcpy(&r,&v,4);return r;}
 int h(int64_t o)const{range(o,2);unsigned v=b[o]|(b[o+1]<<8);return v<32768?(int)v:(int)v-65536;}
 float f(int64_t o)const{int32_t v=i(o);float x;std::memcpy(&x,&v,4);if(!std::isfinite(x)||std::fabs(x)>1000000)throw std::runtime_error("Invalid vertex or bone");return x;}
 void header()const{range(0,244);if(i(0)!=0x54534449||i(4)!=10)throw std::runtime_error("Not a GoldSrc v10 model");}
};
inline int count(int n,int max){if(n<0||n>max)throw std::runtime_error("Invalid model count");return n;}
inline V transform(const Bone& b,V p){return {b.m[0][0]*p.x+b.m[0][1]*p.y+b.m[0][2]*p.z+b.m[0][3],b.m[1][0]*p.x+b.m[1][1]*p.y+b.m[1][2]*p.z+b.m[1][3],b.m[2][0]*p.x+b.m[2][1]*p.y+b.m[2][2]*p.z+b.m[2][3]};}
inline std::vector<unsigned char> read(const std::string& file){std::ifstream in(file.c_str(),std::ios::binary|std::ios::ate);if(!in)return {};auto n=in.tellg();if(n<=0||n>32*1024*1024)throw std::runtime_error("Unsupported file size");std::vector<unsigned char> b((size_t)n);in.seekg(0);if(!in.read((char*)b.data(),n))throw std::runtime_error("Model read failed");return b;}
inline Model parse(const std::vector<unsigned char>& data,const std::vector<unsigned char>& companion={}){
 Reader r{data};r.header();Model out;int nb=count(r.i(140),256);int64_t bo=r.i(144);r.range(bo,112LL*nb);
 for(int j=0;j<nb;++j){int64_t o=bo+j*112;int p=r.i(o+32);if(p < -1||p>=j)throw std::runtime_error("Invalid bone parent");float x=r.f(o+64),y=r.f(o+68),z=r.f(o+72),a=r.f(o+76),b=r.f(o+80),c=r.f(o+84);float sx=std::sin(a),cx=std::cos(a),sy=std::sin(b),cy=std::cos(b),sz=std::sin(c),cz=std::cos(c);Bone m={{{cz*cy,cz*sy*sx-sz*cx,cz*sy*cx+sz*sx,x},{sz*cy,sz*sy*sx+cz*cx,sz*sy*cx-cz*sx,y},{-sy,cy*sx,cy*cx,z}},p};if(p>=0){Bone q=m;const Bone& parent=out.bones[p];for(int k=0;k<3;++k)for(int l=0;l<4;++l)m.m[k][l]=parent.m[k][0]*q.m[0][l]+parent.m[k][1]*q.m[1][l]+parent.m[k][2]*q.m[2][l]+(l==3?parent.m[k][3]:0); }out.bones.push_back(m);}
 int nh=count(r.i(156),256);int64_t hb=r.i(160);r.range(hb,32LL*nh);for(int j=0;j<nh;++j){int64_t o=hb+j*32;int bone=r.i(o);if(bone<0||bone>=nb)throw std::runtime_error("Invalid hitbox bone");V lo={r.f(o+8),r.f(o+12),r.f(o+16)},hi={r.f(o+20),r.f(o+24),r.f(o+28)};Hitbox box;for(int k=0;k<8;++k)box.corners[k]=transform(out.bones[bone],{(k&1)?hi.x:lo.x,(k&2)?hi.y:lo.y,(k&4)?hi.z:lo.z});out.hitboxes.push_back(box);}
 std::vector<int> skin; Reader t{r.i(180)?data:companion};if(!t.b.empty()){t.header();int nt=count(t.i(180),256);int64_t base=t.i(184);t.range(base,80LL*nt);size_t budget=0;for(int j=0;j<nt;++j){int64_t o=base+j*80,at=t.i(o+76);int w=t.i(o+68),h=t.i(o+72);if(w<1||w>2048||h<1||h>2048)throw std::runtime_error("Invalid texture dimensions");int n=w*h;t.range(at,n+768);budget+=3ULL*n;if(budget>64*1024*1024)throw std::runtime_error("Texture limit");Texture tex{w,h,{}};tex.rgb.resize(3*n);for(int k=0;k<n;++k){int64_t pal=at+n+3*t.b[at+k];for(int l=0;l<3;++l)tex.rgb[3*k+l]=t.b[pal+l];}out.textures.push_back(std::move(tex));}int n=count(t.i(192),4096);int64_t off=t.i(200);t.range(off,2LL*n);for(int j=0;j<n;++j)skin.push_back(t.h(off+j*2));}
 int parts=count(r.i(204),128);int64_t bp=r.i(208);r.range(bp,76LL*parts);
 for(int part=0;part<parts;++part){int64_t b=bp+76*part,mo=r.i(b+72);if(!count(r.i(b+64),128))continue;r.range(mo,112);int n=count(r.i(mo+80),65535),meshes=count(r.i(mo+72),1024);int64_t vi=r.i(mo+88),bi=r.i(mo+84),mi=r.i(mo+76);r.range(vi,n*12LL);r.range(bi,n);r.range(mi,meshes*20LL);std::vector<V> v;for(int k=0;k<n;++k){V p={r.f(vi+k*12),r.f(vi+k*12+4),r.f(vi+k*12+8)};int bn=data[bi+k];if(nb&&bn>=nb)throw std::runtime_error("Invalid vertex bone");v.push_back(nb?transform(out.bones[bn],p):p);}for(int k=0;k<meshes;++k){int64_t m=mi+k*20,o=r.i(m+4);int ref=r.i(m+8),tex=(ref>=0&&ref<(int)skin.size())?skin[ref]:ref;if(tex<0||tex>=(int)out.textures.size())tex=-1;for(;;){int s=r.h(o);o+=2;if(!s)break;int nc=std::abs(s);if(nc<3||nc>4096)throw std::runtime_error("Invalid triangle command");r.range(o,nc*8LL);std::vector<Point> q;for(int j=0;j<nc;++j,o+=8){int idx=r.h(o);if(idx<0||idx>=n)throw std::runtime_error("Invalid vertex index");q.push_back({v[idx],(float)r.h(o+4),(float)r.h(o+6)});}for(int j=2;j<nc;++j){if(out.tris.size()>=20000)throw std::runtime_error("Triangle limit");int a=s<0?0:(j%2?j-1:j-2),b=s<0?j-1:(j%2?j-2:j-1);Tri tr={{q[a],q[b],q[j]},tex};out.tris.push_back(tr);}}}}
 if(out.tris.empty())throw std::runtime_error("No model geometry");
 return out;
}
struct View {int w=192,h=256;float angle=25;int mode=0;float color[3]={1,1,1};float glow[3]={.66f,.55f,.98f};int glowRadius=0;};
struct Projected {float x,y,z;};
struct Frame {std::vector<unsigned char> rgba;float left=0,right=0,top=0,bottom=0;std::vector<Projected> bones;std::vector<Projected> hitboxCorners;};
inline Frame render(const Model& m,const View& v){if(v.w<1||v.h<1||v.w>512||v.h>512||m.tris.empty())throw std::runtime_error("Invalid preview size");Frame out;int n=v.w*v.h;out.rgba.assign(n*4,0);std::vector<float> depth(n,-1e30f);float a=v.angle*.01745329252f,ca=std::cos(a),sa=std::sin(a);auto rot=[&](V p)->V{return {p.x*ca-p.y*sa,p.x*sa+p.y*ca,p.z};};float loY=1e30f,hiY=-loY,loZ=loY,hiZ=hiY;for(const auto& t:m.tris)for(const auto& q:t.p){V p=rot(q.p);loY=(std::min)(loY,p.y);hiY=(std::max)(hiY,p.y);loZ=(std::min)(loZ,p.z);hiZ=(std::max)(hiZ,p.z);}float sc=(std::min)((v.w-32.f)/(std::max)(1.f,hiY-loY),(v.h-48.f)/(std::max)(1.f,hiZ-loZ));auto proj=[&](V p)->Projected{p=rot(p);return {v.w*.5f+(p.y-(loY+hiY)*.5f)*sc,v.h*.5f-(p.z-(loZ+hiZ)*.5f)*sc,p.x};};out.left=v.w*.5f-(hiY-loY)*sc*.5f;out.right=v.w-out.left;out.top=v.h*.5f-(hiZ-loZ)*sc*.5f;out.bottom=v.h-out.top;for(const auto& b:m.bones)out.bones.push_back(proj(transform(b,{0,0,0})));for(const auto& box:m.hitboxes)for(auto p:box.corners)out.hitboxCorners.push_back(proj(p));
 long long rasterBudget=0;
 for(const auto& t:m.tris){Projected p[3]={proj(t.p[0].p),proj(t.p[1].p),proj(t.p[2].p)};float det=(p[1].y-p[2].y)*(p[0].x-p[2].x)+(p[2].x-p[1].x)*(p[0].y-p[2].y);if(std::fabs(det)<.0001f)continue;int x0=(int)clamp(std::floor((std::min)(p[0].x,(std::min)(p[1].x,p[2].x))),0,v.w-1.f),x1=(int)clamp(std::ceil((std::max)(p[0].x,(std::max)(p[1].x,p[2].x))),0,v.w-1.f),y0=(int)clamp(std::floor((std::min)(p[0].y,(std::min)(p[1].y,p[2].y))),0,v.h-1.f),y1=(int)clamp(std::ceil((std::max)(p[0].y,(std::max)(p[1].y,p[2].y))),0,v.h-1.f);rasterBudget+=(long long)(x1-x0+1)*(y1-y0+1);if(rasterBudget>25000000)throw std::runtime_error("Preview raster limit");for(int y=y0;y<=y1;++y)for(int x=x0;x<=x1;++x){float dx=x+.5f-p[2].x,dy=y+.5f-p[2].y,w0=((p[1].y-p[2].y)*dx+(p[2].x-p[1].x)*dy)/det,w1=((p[2].y-p[0].y)*dx+(p[0].x-p[2].x)*dy)/det,w2=1-w0-w1;if(w0<0||w1<0||w2<0)continue;int k=y*v.w+x;float z=w0*p[0].z+w1*p[1].z+w2*p[2].z;if(z<=depth[k])continue;depth[k]=z;float rgb[3]={.55f,.55f,.58f};if(t.texture>=0){const auto& tex=m.textures[t.texture];int s=(int)clamp(w0*t.p[0].s+w1*t.p[1].s+w2*t.p[2].s,0,tex.w-1.f),u=(int)clamp(w0*t.p[0].t+w1*t.p[1].t+w2*t.p[2].t,0,tex.h-1.f);for(int c=0;c<3;++c)rgb[c]=tex.rgb[(u*tex.w+s)*3+c]/255.f;}for(int c=0;c<3;++c){float col=v.mode==3?v.color[c]:v.mode==2?v.color[c]*.85f:v.mode==1?rgb[c]*v.color[c]:rgb[c];out.rgba[4*k+c]=(unsigned char)(255*clamp(col,0,1));}out.rgba[4*k+3]=255;}}
 int radius=(int)clamp((float)v.glowRadius,0,12);if(radius){for(int y=0;y<v.h;++y)for(int x=0;x<v.w;++x){int k=y*v.w+x;if(depth[k]>-1e29f)continue;int best=radius+1;for(int d=1;d<=radius;++d){if((x>=d&&depth[k-d]>-1e29f)||(x+d<v.w&&depth[k+d]>-1e29f)||(y>=d&&depth[k-d*v.w]>-1e29f)||(y+d<v.h&&depth[k+d*v.w]>-1e29f)){best=d;break;}}if(best<=radius){for(int c=0;c<3;++c)out.rgba[k*4+c]=(unsigned char)(255*clamp(v.glow[c],0,1));out.rgba[k*4+3]=(unsigned char)(180*(radius+1-best)/(radius+1));}}}return out;
}
}
