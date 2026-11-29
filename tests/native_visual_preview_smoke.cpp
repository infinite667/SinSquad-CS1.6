// Isolated ImGui integration test. No real game or OpenGL context is used.
#include "imgui.h"
#include "cvar.h"
#include <cassert>
#include <cstdio>
#include <map>
using GLenum=unsigned int;using GLuint=unsigned int;using GLint=int;using HGLRC=void*;
#define GL_TEXTURE_BINDING_2D 1
#define GL_TEXTURE_2D 2
#define GL_TEXTURE_MIN_FILTER 3
#define GL_TEXTURE_MAG_FILTER 4
#define GL_LINEAR 5
#define GL_UNPACK_ALIGNMENT 6
#define GL_UNPACK_ROW_LENGTH 7
#define GL_UNPACK_SKIP_ROWS 8
#define GL_UNPACK_SKIP_PIXELS 9
#define GL_RGBA 10
#define GL_UNSIGNED_BYTE 11
static std::map<GLenum,GLint> glState;static int uploads=0;
static HGLRC wglGetCurrentContext(){return (void*)1;}
static void glGetIntegerv(GLenum e,GLint* p){*p=glState[e];}
static void glGenTextures(int,GLuint* p){*p=99;}
static void glBindTexture(GLenum,GLuint t){glState[GL_TEXTURE_BINDING_2D]=t;}
static void glTexParameteri(GLenum,GLenum,GLint){}
static void glPixelStorei(GLenum e,GLint v){glState[e]=v;}
static void glTexImage2D(GLenum,int,int,int,int,int,GLenum,GLenum,const void* data){assert(data);++uploads;}
struct {int iTeam;} g_Local;
struct {const char*(*pfnGetGameDirectory)();} g_Engine;
CVARlist cvar{};
#include "native_visual_preview.h"
int main(){ImGui::CreateContext();auto& io=ImGui::GetIO();io.DisplaySize=ImVec2(850,700);io.DeltaTime=1.f/60;unsigned char* pix;int w,h;io.Fonts->GetTexDataAsRGBA32(&pix,&w,&h);io.Fonts->SetTexID((void*)1);io.IniFilename=nullptr;
 using namespace ss_native_preview;g_Local.iTeam=1;cvar.visual_box=1;cvar.visual_health=1;cvar.visual_name=1;cvar.visual_weapon=1;cvar.visual_alpha=1;cvar.visual_box_height=1;cvar.visual_box_width=1;cvar.esp_enemy[0]=1;cvar.esp_glow_enabled=1;cvar.esp_glow_strength=1;cvar.esp_glow_rgb[0]=1;cvar.chams_player=3;cvar.chams_enemy[1]=1;cvar.chams_player_glow=1;cvar.chams_glow_width=6;
 // Seed a synthetic model cache, so this exercises the native draw and upload branch.
 ss_preview::Tri tri={{{{0,-10,0},0,0},{{0,10,0},0,0},{{0,0,20},0,0}},-1};cache.model.tris.push_back(tri);cache.path="cstrike/models/player/gign/gign";cache.loaded=true;
 glState[GL_TEXTURE_BINDING_2D]=7;glState[GL_UNPACK_ALIGNMENT]=4;glState[GL_UNPACK_ROW_LENGTH]=3;glState[GL_UNPACK_SKIP_ROWS]=2;glState[GL_UNPACK_SKIP_PIXELS]=1;
 for(int n=0;n<3;n++){ImGui::NewFrame();ImGui::SetNextWindowSize(ImVec2(600,600));ImGui::SetNextWindowPos(ImVec2(10,10));ImGui::Begin("Preview smoke");draw();ImGui::End();ImGui::Render();assert(ImGui::GetDrawData()->TotalVtxCount>0);assert(glState[GL_TEXTURE_BINDING_2D]==7&&glState[GL_UNPACK_ALIGNMENT]==4&&glState[GL_UNPACK_ROW_LENGTH]==3&&glState[GL_UNPACK_SKIP_ROWS]==2&&glState[GL_UNPACK_SKIP_PIXELS]==1);}
 assert(uploads==1);angle=55;ImGui::NewFrame();ImGui::SetNextWindowSize(ImVec2(600,600));ImGui::SetNextWindowPos(ImVec2(10,10));ImGui::Begin("Preview smoke");draw();ImGui::End();ImGui::Render();assert(uploads==2);
 g_Local.iTeam=2;ImGui::NewFrame();ImGui::SetNextWindowSize(ImVec2(600,600));ImGui::SetNextWindowPos(ImVec2(10,10));ImGui::Begin("Preview smoke");draw();ImGui::End();ImGui::Render();assert(cache.path=="cstrike/models/player/leet/leet"&&!cache.loaded); // expected missing file branch
 relation=1;ImGui::NewFrame();ImGui::SetNextWindowSize(ImVec2(600,600));ImGui::SetNextWindowPos(ImVec2(10,10));ImGui::Begin("Preview smoke");draw();ImGui::End();ImGui::Render();assert(cache.path=="cstrike/models/player/gign/gign");
 ImGui::DestroyContext();std::puts("Native preview draw, cached upload, GL state restoration (mock), team switching and missing-file path passed");}
