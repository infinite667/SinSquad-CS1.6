#pragma once
// Draw a decorative border on an already-present overlay box; shared with preview.
namespace ss_style {
inline float unit(float x){return x>=0.f?(x<=1.f?x:1.f):0.f;}
inline void boxGlow(ImDrawList* d,ImVec2 a,ImVec2 b,const float* rgb,float strength,float alpha,float rounding){
 strength=unit(strength)*unit(alpha);if(strength<=0.f)return;
 const float left=a.x<b.x?a.x:b.x,right=a.x>b.x?a.x:b.x,top=a.y<b.y?a.y:b.y,bottom=a.y>b.y?a.y:b.y;
 for(int i=5;i>=1;--i){float w=(float)i;ImU32 color=ImGui::ColorConvertFloat4ToU32(ImVec4(unit(rgb[0]),unit(rgb[1]),unit(rgb[2]),strength*(6-w)*.04f));d->AddRect(ImVec2(left-w,top-w),ImVec2(right+w,bottom+w),color,rounding+w,ImDrawCornerFlags_All,1.5f);}
}
}
