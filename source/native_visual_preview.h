#pragma once
#include "model_preview.h"
#include "visual_style.h"
// Included by menu.cpp, after client.h. The preview only reads model files and the
// already maintained local-team setting. It never submits an entity to the game renderer.
namespace ss_native_preview {
struct Cache {
 ss_preview::Model model; ss_preview::Frame frame;
 std::string path, error; bool loaded=false, rendered=false;
 ss_preview::View last; GLuint tex=0; HGLRC context=0;
};
static Cache cache;
static int relation=0, fallbackTeam=0, choices[2]={0,0};
static float angle=25.f;
static bool same(const ss_preview::View& a,const ss_preview::View& b){if(a.w!=b.w||a.h!=b.h||a.angle!=b.angle||a.mode!=b.mode||a.glowRadius!=b.glowRadius)return false;for(int i=0;i<3;++i)if(a.color[i]!=b.color[i]||a.glow[i]!=b.glow[i])return false;return true;}
static ImU32 rgb(const float* c,float alpha=1.f){return ImGui::ColorConvertFloat4ToU32(ImVec4(ss_preview::clamp(c[0],0,1),ss_preview::clamp(c[1],0,1),ss_preview::clamp(c[2],0,1),ss_preview::clamp(alpha,0,1)));}
static void upload(Cache& c,int w,int h){HGLRC context=wglGetCurrentContext();if(!context)throw std::runtime_error("No OpenGL context");if(c.context!=context){c.tex=0;c.context=context;}GLint old=0;glGetIntegerv(GL_TEXTURE_BINDING_2D,&old);if(!c.tex)glGenTextures(1,&c.tex);if(!c.tex)throw std::runtime_error("Texture allocation failed");glBindTexture(GL_TEXTURE_2D,c.tex);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR);const GLenum stores[]={GL_UNPACK_ALIGNMENT,GL_UNPACK_ROW_LENGTH,GL_UNPACK_SKIP_ROWS,GL_UNPACK_SKIP_PIXELS};GLint saved[4];for(int i=0;i<4;++i){glGetIntegerv(stores[i],&saved[i]);glPixelStorei(stores[i],i==0?1:0);}glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA,w,h,0,GL_RGBA,GL_UNSIGNED_BYTE,c.frame.rgba.data());for(int i=0;i<4;++i)glPixelStorei(stores[i],saved[i]);glBindTexture(GL_TEXTURE_2D,old);}
static void textCentered(ImDrawList* d,float x,float y,ImU32 color,const char* text){d->AddText(ImVec2(x-ImGui::CalcTextSize(text).x*.5f,y),color,text);}
static void draw(){
 ImGui::Separator(); ImGui::TextUnformatted("Player model preview");
 int local=g_Local.iTeam; if(local!=1&&local!=2){const char* teams[]={"Terrorist","Counter-Terrorist"};ImGui::TextDisabled("Not joined: choose a preview team");ImGui::Combo("Local team##preview",&fallbackTeam,teams,2);local=fallbackTeam+1;}else ImGui::TextDisabled("Local team: %s (automatic)",local==1?"Terrorist":"Counter-Terrorist");
 const char* relations[]={"Enemy","Teammate"};ImGui::Combo("Preview target",&relation,relations,2);int faction=relation?local:3-local;const char* models[2][4]={{"leet","arctic","guerilla","terror"},{"gign","sas","gsg9","urban"}};ImGui::Combo("Player model",&choices[faction-1],models[faction-1],4);const char* model=models[faction-1][choices[faction-1]];ImGui::SliderFloat("Rotation",&angle,0,360,"%.0f deg");
 const char* root=g_Engine.pfnGetGameDirectory?g_Engine.pfnGetGameDirectory():0;std::string dir=root&&*root?root:"cstrike";std::string base=dir+"/models/player/"+model+"/"+model;
 if(ImGui::Button("Reload model")||cache.path!=base){cache.path=base;cache.loaded=false;cache.rendered=false;cache.error.clear();try{auto data=ss_preview::read(base+".mdl");if(data.empty())throw std::runtime_error("Model file not found in game directory");auto companion=ss_preview::read(base+"T.mdl");cache.model=ss_preview::parse(data,companion);cache.loaded=true;}catch(const std::exception& e){cache.error=e.what();}}
 if(!cache.loaded){ImGui::TextWrapped("%s",cache.error.c_str());ImGui::TextWrapped("Expected: %s.mdl",base.c_str());return;}
 ss_preview::View view;view.angle=angle;view.mode=(int)ss_preview::clamp(cvar.chams_player,0,3);if(cvar.skeleton_models==1)view.mode=0;const float* tint=relation?cvar.chams_team:cvar.chams_enemy;for(int i=0;i<3;++i){view.color[i]=ss_preview::clamp(tint[i],0,1);view.glow[i]=ss_preview::clamp(cvar.chams_glow_rgb[i],0,1);}view.glowRadius=cvar.chams_player_glow&&cvar.skeleton_models!=1?(int)ss_preview::clamp(cvar.chams_glow_width*.5f,0,12):0;
 try{if(!cache.rendered||!same(view,cache.last)||cache.context!=wglGetCurrentContext()){cache.frame=ss_preview::render(cache.model,view);upload(cache,view.w,view.h);cache.last=view;cache.rendered=true;cache.error.clear();}}catch(const std::exception& e){cache.error=e.what();cache.rendered=false;ImGui::TextWrapped("Preview: %s",cache.error.c_str());return;}
 ImGui::TextDisabled("%s / %s",faction==1?"Terrorist":"Counter-Terrorist",model);ImVec2 p=ImGui::GetCursorScreenPos();ImDrawList* d=ImGui::GetWindowDrawList();d->AddRectFilled(p,ImVec2(p.x+view.w,p.y+view.h),IM_COL32(12,10,19,255),6);ImGui::Image((ImTextureID)(size_t)cache.tex,ImVec2((float)view.w,(float)view.h));
 const float* esp=relation?cvar.esp_team:cvar.esp_enemy;ImU32 ec=rgb(esp,cvar.visual_alpha);const ss_preview::Frame& f=cache.frame;float cx=(f.left+f.right)*.5f,cy=(f.top+f.bottom)*.5f;float h=(f.bottom-f.top)*ss_preview::clamp(cvar.visual_box_height,.05f,1.f),w=h*ss_preview::clamp(cvar.visual_box_width,.05f,1.f)/3.f;float top=cy-h*.5f,bot=cy+h*.5f;float left=cx-w,right=cx+w;
 d->PushClipRect(p,ImVec2(p.x+view.w,p.y+view.h),true);
 if(cvar.visual_box){if(cvar.esp_glow_enabled)ss_style::boxGlow(d,ImVec2(p.x+left,p.y+top),ImVec2(p.x+right,p.y+bot),cvar.esp_glow_rgb,cvar.esp_glow_strength,cvar.visual_alpha,cvar.visual_rounding);d->AddRect(ImVec2(p.x+left-1,p.y+top-1),ImVec2(p.x+right+1,p.y+bot+1),IM_COL32(0,0,0,255),cvar.visual_rounding);d->AddRect(ImVec2(p.x+left,p.y+top),ImVec2(p.x+right,p.y+bot),ec,cvar.visual_rounding);}
 if(cvar.visual_health){float x=p.x+right+4;d->AddRectFilled(ImVec2(x,p.y+top),ImVec2(x+4,p.y+bot),IM_COL32(36,40,40,255));d->AddRectFilled(ImVec2(x,p.y+top+h*.2f),ImVec2(x+4,p.y+bot),IM_COL32(83,218,123,255));}
 if(cvar.visual_name)textCentered(d,p.x+cx,p.y+top-16,ec,relation?"Teammate (sample)":"Enemy (sample)");if(cvar.visual_weapon)textCentered(d,p.x+cx,p.y+bot+3,ec,faction==1?"AK-47 (sample)":"M4A1 (sample)");
 if(cvar.skeleton_player_bone||cvar.skeleton_models==1){for(size_t i=0;i<cache.model.bones.size();++i){int b=cache.model.bones[i].parent;if(b<0)continue;auto a=f.bones[i];auto q=f.bones[b];d->AddLine(ImVec2(p.x+a.x,p.y+a.y),ImVec2(p.x+q.x,p.y+q.y),ec,1.3f);}}
 if(cvar.skeleton_player_hitbox||cvar.skeleton_models==2){for(size_t i=0;i+7<f.hitboxCorners.size();i+=8)for(int k=0;k<8;++k)for(int bit=1;bit<=4;bit*=2){if(k&bit)continue;auto a=f.hitboxCorners[i+k],b=f.hitboxCorners[i+(k|bit)];d->AddLine(ImVec2(p.x+a.x,p.y+a.y),ImVec2(p.x+b.x,p.y+b.y),ec,1.f);}}
 d->PopClipRect();ImGui::TextDisabled("Original mesh / static pose; effects approximated.");if(relation&&!cvar.visual_visual_team)ImGui::TextDisabled("Teammate visuals disabled in-game.");
}
}
