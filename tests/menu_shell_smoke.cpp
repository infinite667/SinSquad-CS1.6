// Standalone UI-only smoke harness; extracted from source/menu.cpp. Does not compile or execute the game DLL.
#include "imgui.h"
#include "imgui_internal.h"
#include <cstring>
#include "cvar.h"
#include <cstddef>
#include <cassert>
#include <cstdio>
CVARlist cvar{};
int MenuTab=0;
bool bShowMenu=true, loadtexture=false, show_app_console=false;
unsigned int texture_id[1024]{};
unsigned long ModeChangeDelay=0;
unsigned long GetTickCount(){return 0;}
enum {LEGIT=1,RAGE,KNIFE,VISUAL,MODEL,BUNNY,WAYPOINT,SETTINGS};
void MenuRage(){} void MenuChams(){} void MenuEsp(){} void MenuMisc(){}
void KeyBind(float&,const char*){} void HudKeyBind(float&,const char* label,bool){ ImGui::PushID(label); ImGui::Button("[No key]"); ImGui::SameLine(); ImGui::TextUnformatted(label); ImGui::PopID(); } void func_player_toggle(){} void SaveCvar(){}
ImFont* ss_menu_font=nullptr;

void ShowHelpMarker(const char*){ ImGui::TextDisabled("(?)"); }
struct { bool Record=false; } autoroute; struct { void exec(const char*){} } cmd;
static float PanelWidth()
{
    const float total=ImGui::GetWindowContentRegionWidth();
    const float avail=ImGui::GetContentRegionAvailWidth();
    const float half=(total-ImGui::GetStyle().ItemSpacing.x)*0.5f;
    const float width=total<490.0f ? avail : (avail<half ? avail : half);
    return width>1.0f ? width : 1.0f;
}
static ImVec2 PanelSize(float oldHeight) { return ImVec2(PanelWidth(), oldHeight*1.23f+16.0f); }
// Budget for the actual framed widget rows rather than the legacy font size.
static ImVec2 RoomyPanel(float rows, float extra = 0.0f)
{
    return ImVec2(PanelWidth(), 2.0f*ImGui::GetStyle().WindowPadding.y + rows*ImGui::GetFrameHeightWithSpacing() + extra);
}
static float PickerWidth()
{
    const float w = ImGui::GetContentRegionAvailWidth() - 4.0f;
    return w < 185.0f ? (w > 30.0f ? w : 30.0f) : 185.0f;
}

void Spacing()
{
    if (ImGui::GetWindowContentRegionWidth() >= 490.0f) ImGui::SameLine();
    else ImGui::Spacing();
}

bool ComboBox(const char* label, float* current_item, const char* const items[], int items_count, int height_in_items) 
{
	ImGui::PushItemWidth(-1);
	char str[256];
	sprintf(str, "##%s", label);
	const bool value_changed = ImGui::Combo(str, current_item, Items_ArrayGetter, (void*)items, items_count, height_in_items);
	ImGui::PopItemWidth();
	return value_changed;
}

bool SliderFloat(const char* label, float* v, float v_min, float v_max, const char* format)
{
	ImGui::PushItemWidth(-1);
	char str[256];
	sprintf(str, "##%s", label);
	const bool value_changed = ImGui::SliderFloat(str, v, v_min, v_max, format);
	ImGui::PopItemWidth();
	return value_changed;
}

void MenuKnifebot()
{
	ImGui::BeginChild("Knifebot - General", RoomyPanel(7), true);
	{
		ImGui::Text("Knifebot"), ImGui::Separator();

		ImGui::Checkbox("Activate", &cvar.knifebot_active);
		ImGui::Checkbox("Aim Team", &cvar.knifebot_team);
		ImGui::Checkbox("Silent", &cvar.knifebot_silent);
		ImGui::Checkbox("Perfect Silent", &cvar.knifebot_perfect_silent);
	}
	ImGui::EndChild();

	Spacing();

	ImGui::BeginChild("Empty", RoomyPanel(7), true);
	{
		ImGui::Text("Attack settings"), ImGui::Separator();

		SliderFloat("Fov", &cvar.knifebot_fov, 0.f, 180.f, "Fov: %.1f");
		ImGui::Text("Knife Attack Method");
		const char* listbox_attack[] = { "Slash", "Stab" };
		ComboBox("Knife Attack Method", &cvar.knifebot_attack, listbox_attack, IM_ARRAYSIZE(listbox_attack), 2);
		if (cvar.knifebot_attack == 0)SliderFloat("Slash Distance", &cvar.knifebot_attack_distance, 0.f, 100.f, "Slash Distance: %.0f");
		if (cvar.knifebot_attack == 1)SliderFloat("Stab Distance", &cvar.knifebot_attack2_distance, 0.f, 100.f, "Stab Distance: %.0f");
	}
	ImGui::EndChild();
}

void MenuKz()
{
	ImGui::BeginChild("Kz - General", RoomyPanel(9), true);
	{
		ImGui::Text("Movement"), ImGui::Separator();
		
		ImGui::Checkbox("Bhop", &cvar.kz_bhop);
		ImGui::Checkbox("Fast Run", &cvar.kz_fast_run);
		ImGui::Checkbox("GStrafe", &cvar.kz_gstrafe);
		ImGui::Checkbox("Jump Bug", &cvar.kz_jump_bug);
		ImGui::Checkbox("Jump Bug Auto", &cvar.kz_jump_bug_auto);
		ImGui::Checkbox("Strafe", &cvar.kz_strafe);
	}
	ImGui::EndChild();

	Spacing();

	ImGui::BeginChild("Kz2 - General", RoomyPanel(9), true);
	{
		ImGui::Text("Keybinds"), ImGui::Separator();
		
		ImGui::Checkbox("Kz Window", &cvar.kz_show_kz);
		HudKeyBind(cvar.kz_bhop_key, "Bhop Key", false); ImGui::SameLine(); ShowHelpMarker("Only working in game");
		HudKeyBind(cvar.kz_fastrun_key, "Fastrun Key", false); ImGui::SameLine(); ShowHelpMarker("Only working in game");
		HudKeyBind(cvar.kz_gstrafe_key, "Gstrafe Key", false); ImGui::SameLine(); ShowHelpMarker("Only working in game");
		HudKeyBind(cvar.kz_jumpbug_key, "Jumpbug Key", false); ImGui::SameLine(); ShowHelpMarker("Only working in game");
		HudKeyBind(cvar.kz_strafe_key, "Strafe Key", false); ImGui::SameLine(); ShowHelpMarker("Only working in game");
	}
	ImGui::EndChild();
}

void MenuRoute()
{
	ImGui::BeginChild("Route - General", RoomyPanel(10), true);
	{
		ImGui::Text("Route"), ImGui::Separator();
		
		ImGui::Checkbox("Auto Direction", &cvar.route_direction);
		SliderFloat("Direction Steps", &cvar.route_direction_step, 1.f, 10.f, "Direction Steps: %.0f");
		ImGui::Checkbox("Auto Jump", &cvar.route_jump);
		SliderFloat("Jump Steps", &cvar.route_jump_step, 1.f, 10.f, "Jump Steps: %.0f");
		ImGui::Checkbox("Draw Route", &cvar.route_draw);
		const char* listbox_route[] = { "Stay In Way", "Go After Enemy" };
		ComboBox("Route Mode.", &cvar.route_mode, listbox_route, IM_ARRAYSIZE(listbox_route), 2);
		ImGui::Checkbox("Visual While Rushing", &cvar.route_draw_visual);
	}
	ImGui::EndChild();

	Spacing();

	ImGui::BeginChild("Route Record - General", RoomyPanel(10), true);
	{
		ImGui::Text("Route Record"), ImGui::Separator();
		
		ImVec4 prevColor = ImGui::GetStyle().Colors[ImGuiCol_Text];
		ImGui::GetStyle().Colors[ImGuiCol_Text] = ImVec4(0.0f, 1.0f, 0.0f, 1.0f);
		if (ImGui::Button("Start"))cmd.exec("route_record_start");
		ImGui::GetStyle().Colors[ImGuiCol_Text] = prevColor;
		if (autoroute.Record)ImGui::SameLine(), ImGui::TextColored(ImVec4(0.0f, 1.0f, 0.0f, 1.0f), "Recording!");
		prevColor = ImGui::GetStyle().Colors[ImGuiCol_Text];
		ImGui::GetStyle().Colors[ImGuiCol_Text] = ImVec4(1.0f, 0.0f, 0.0f, 1.0f);
		if (ImGui::Button("Stop"))cmd.exec("route_record_stop");
		ImGui::GetStyle().Colors[ImGuiCol_Text] = prevColor;
		if (!autoroute.Record)ImGui::SameLine(), ImGui::Text("Recording Stopped!");
		if (ImGui::Button("Add Point"))cmd.exec("route_record_add");
		if (ImGui::Button("Clear"))cmd.exec("route_clear");
		if (ImGui::Button("Save"))cmd.exec("route_save");
		if (ImGui::Button("Load"))cmd.exec("route_load");
		HudKeyBind(cvar.route_rush_key, "Rush Key", false); ImGui::SameLine(); ShowHelpMarker("Only working in game");
	}
	ImGui::EndChild();
}

void MenuColor()
{
	ImGui::BeginChild("Color - General", RoomyPanel(5, 225), true);
	{
		ImGui::Text("Color"), ImGui::Separator();
		
		ImVec4 prevColor = ImGui::GetStyle().Colors[ImGuiCol_FrameBg];
		ImVec4 prevColor2 = ImGui::GetStyle().Colors[ImGuiCol_Text];
		ImGui::GetStyle().Colors[ImGuiCol_Text] = ImVec4(1.0f, 0.0f, 0.0f, 1.0f);
		ImGui::GetStyle().Colors[ImGuiCol_FrameBg] = ImVec4(1.0f, 0.0f, 0.0f, 0.5f);
		SliderFloat("Color Red", &cvar.color_red, 0.f, 1.f, "Color Red: %.3f");
		ImGui::GetStyle().Colors[ImGuiCol_FrameBg] = prevColor;
		ImGui::GetStyle().Colors[ImGuiCol_Text] = prevColor2;

		prevColor = ImGui::GetStyle().Colors[ImGuiCol_FrameBg];
		prevColor2 = ImGui::GetStyle().Colors[ImGuiCol_Text];
		ImGui::GetStyle().Colors[ImGuiCol_Text] = ImVec4(0.0f, 1.0f, 0.0f, 1.0f);
		ImGui::GetStyle().Colors[ImGuiCol_FrameBg] = ImVec4(0.0f, 1.0f, 0.0f, 0.5f);
		SliderFloat("Color Green", &cvar.color_green, 0.f, 1.f, "Color Green: %.3f");
		ImGui::GetStyle().Colors[ImGuiCol_FrameBg] = prevColor;
		ImGui::GetStyle().Colors[ImGuiCol_Text] = prevColor2;

		prevColor = ImGui::GetStyle().Colors[ImGuiCol_FrameBg];
		prevColor2 = ImGui::GetStyle().Colors[ImGuiCol_Text];
		ImGui::GetStyle().Colors[ImGuiCol_Text] = ImVec4(0.0f, 0.0f, 1.0f, 1.0f);
		ImGui::GetStyle().Colors[ImGuiCol_FrameBg] = ImVec4(0.0f, 0.0f, 1.0f, 0.5f);
		SliderFloat("Color Blue", &cvar.color_blue, 0.f, 1.f, "Color Blue: %.3f");
		ImGui::GetStyle().Colors[ImGuiCol_FrameBg] = prevColor;
		ImGui::GetStyle().Colors[ImGuiCol_Text] = prevColor2;

		float crl[3];
		crl[0] = cvar.color_red, crl[1] = cvar.color_green, crl[2] = cvar.color_blue;
		ImGui::PushItemWidth(PickerWidth());
		ImGui::ColorPicker3("##1", crl, ImGuiColorEditFlags_NoSidePreview | ImGuiColorEditFlags_RGB | ImGuiColorEditFlags_PickerHueWheel);
		ImGui::PopItemWidth();
		cvar.color_red = crl[0], cvar.color_green = crl[1], cvar.color_blue = crl[2];
	}
	ImGui::EndChild();

	Spacing();

	ImGui::BeginChild("Color2", RoomyPanel(5), true);
	{
		ImGui::Text("Color animation"), ImGui::Separator();
		
		ImGui::Checkbox("Random Color", &cvar.color_random);
		SliderFloat("Speed", &cvar.color_speed, -10.f, 10.f, "Color Change Speed: %.0f");
	}
	ImGui::EndChild();
}

void MenuLegit()
{
	// Category and weapon controls: one compact row, with validated indices.
	const char* sections[] = { "Pistols", "Snipers", "Rifles", "Shotguns", "Machine guns", "Submachine guns" };
	const char* pistols[] = { "GLOCK18", "P228", "DEAGLE", "ELITE", "FIVESEVEN", "USP" };
	const char* snipers[] = { "AWP", "SCOUT", "G3SG1", "SG550" };
	const char* rifles[] = { "M4A1", "GALIL", "FAMAS", "AUG", "AK47", "SG552" };
	const char* shotguns[] = { "XM1014", "M3" };
	const char* machine[] = { "M249" };
	const char* smgs[] = { "TMP", "P90", "MP5N", "MAC10", "UMP45" };
	const char* const* weapons[] = { pistols, snipers, rifles, shotguns, machine, smgs };
	const int counts[] = { 6, 4, 6, 2, 1, 5 };
	float& category = cvar.menu_legit_global_section;
	float& weapon = cvar.menu_legit_sub_section;
	if (!(category >= 0.0f && category <= 5.0f)) category = 0.0f;
	category = (float)(int)category;
	ImGui::PushItemWidth(PanelWidth());
	if (ImGui::Combo("##WeaponCategory", &category, sections, IM_ARRAYSIZE(sections), 6)) weapon = 0.0f;
	ImGui::PopItemWidth();
	Spacing();
	const int cat = (int)category;
	if (!(weapon >= 0.0f && weapon < counts[cat])) weapon = 0.0f;
	weapon = (float)(int)weapon;
	ImGui::PushItemWidth(PanelWidth());
	ImGui::Combo("##WeaponChoice", &weapon, weapons[cat], counts[cat], counts[cat]);
	ImGui::PopItemWidth();
	ImGui::Spacing();

}
// Presentation layer only; existing gameplay functions remain unchanged.
static float InterfaceAccent[3] = { 167.0f/255.0f, 139.0f/255.0f, 250.0f/255.0f };
static ImVec4 Tint(float k, float alpha = 1.0f)
{
    return ImVec4(InterfaceAccent[0]*k, InterfaceAccent[1]*k, InterfaceAccent[2]*k, alpha);
}
static void ApplyInterfaceTheme()
{
    ImGuiStyle& st = ImGui::GetStyle();
    st.WindowRounding = 12.0f; st.ChildRounding = 9.0f;
    st.AntiAliasedFill = true; st.AntiAliasedLines = true; st.Alpha = 1.0f;
    st.ScrollbarSize = 9.0f; st.FrameBorderSize = 0.0f;
    st.FrameRounding = 5.0f; st.PopupRounding = 6.0f;
    st.ScrollbarRounding = 6.0f; st.GrabRounding = 5.0f;
    st.WindowPadding = ImVec2(14, 14); st.FramePadding = ImVec2(8, 5);
    st.ItemSpacing = ImVec2(12, 7); st.WindowBorderSize = 1.0f;
    st.ChildBorderSize = 1.0f; st.PopupBorderSize = 1.0f;
    ImVec4* c = st.Colors;
    c[ImGuiCol_Text] = ImVec4(.933f,.914f,.965f,1);
    c[ImGuiCol_TextDisabled] = ImVec4(.64f,.59f,.70f,1);
    c[ImGuiCol_WindowBg] = ImVec4(.047f,.039f,.063f,1);
    c[ImGuiCol_ChildBg] = ImVec4(.098f,.082f,.125f,1);
    c[ImGuiCol_PopupBg] = ImVec4(.11f,.09f,.15f,1);
    c[ImGuiCol_Border] = ImVec4(.18f,.145f,.23f,1);
    c[ImGuiCol_FrameBg] = Tint(.22f); c[ImGuiCol_FrameBgHovered] = Tint(.35f);
    c[ImGuiCol_FrameBgActive] = Tint(.46f);
    c[ImGuiCol_Button] = Tint(.24f); c[ImGuiCol_ButtonHovered] = Tint(.39f); c[ImGuiCol_ButtonActive] = Tint(.53f);
    c[ImGuiCol_Header] = Tint(.30f); c[ImGuiCol_HeaderHovered] = Tint(.44f); c[ImGuiCol_HeaderActive] = Tint(.55f);
    c[ImGuiCol_CheckMark] = Tint(1); c[ImGuiCol_SliderGrab] = Tint(.85f); c[ImGuiCol_SliderGrabActive] = Tint(1);
    c[ImGuiCol_Separator] = c[ImGuiCol_Border]; c[ImGuiCol_SeparatorHovered] = Tint(.75f); c[ImGuiCol_SeparatorActive] = Tint(1);
    c[ImGuiCol_ScrollbarBg] = c[ImGuiCol_WindowBg]; c[ImGuiCol_ScrollbarGrab] = Tint(.34f); c[ImGuiCol_ScrollbarGrabHovered] = Tint(.55f); c[ImGuiCol_ScrollbarGrabActive] = Tint(.85f);
    c[ImGuiCol_TitleBg] = c[ImGuiCol_ChildBg]; c[ImGuiCol_TitleBgActive] = Tint(.25f);
    c[ImGuiCol_MenuBarBg] = c[ImGuiCol_ChildBg]; c[ImGuiCol_TextSelectedBg] = Tint(.50f,.65f);
    c[ImGuiCol_ResizeGrip] = Tint(.35f); c[ImGuiCol_ResizeGripHovered] = Tint(.60f); c[ImGuiCol_ResizeGripActive] = Tint(.85f);
}
static void DrawBrand()
{
    const ImVec2 p=ImGui::GetCursorScreenPos();
    ImDrawList* d=ImGui::GetWindowDrawList();
    const ImU32 purple=IM_COL32(167,139,250,255), white=IM_COL32(238,233,246,255);
    // Filled double-S geometry from the launcher artwork, normalized to a 48-unit square.
    const float scale=0.79f;
    const auto point=[&](float x,float y){return ImVec2(p.x+x*scale,p.y+y*scale);};
    const ImDrawListFlags oldFlags=d->Flags;
    d->Flags &= ~ImDrawListFlags_AntiAliasedFill;
    d->AddTriangleFilled(point(3,38),point(10,31),point(17,38),purple);
    d->AddTriangleFilled(point(17,38),point(10,31),point(15,31),purple);
    d->AddTriangleFilled(point(17,38),point(15,31),point(24,31),purple);
    d->AddTriangleFilled(point(24,31),point(15,31),point(17,28),purple);
    d->AddTriangleFilled(point(24,31),point(17,28),point(24,23),purple);
    d->AddTriangleFilled(point(28,5),point(22,12),point(12,12),purple);
    d->AddTriangleFilled(point(28,5),point(12,12),point(5,5),purple);
    d->AddTriangleFilled(point(5,5),point(12,12),point(5,21),purple);
    d->AddTriangleFilled(point(5,21),point(12,12),point(12,16),purple);
    d->AddTriangleFilled(point(5,21),point(12,16),point(17,28),purple);
    d->AddTriangleFilled(point(17,28),point(12,16),point(24,23),purple);
    d->AddTriangleFilled(point(20,43),point(26,36),point(36,36),white);
    d->AddTriangleFilled(point(20,43),point(36,36),point(43,43),white);
    d->AddTriangleFilled(point(43,43),point(36,36),point(43,27),white);
    d->AddTriangleFilled(point(45,10),point(38,17),point(31,10),white);
    d->AddTriangleFilled(point(31,10),point(38,17),point(33,17),white);
    d->AddTriangleFilled(point(31,10),point(33,17),point(24,17),white);
    d->AddTriangleFilled(point(24,17),point(33,17),point(31,20),white);
    d->AddTriangleFilled(point(24,17),point(31,20),point(24,25),white);
    d->AddTriangleFilled(point(24,25),point(31,20),point(36,32),white);
    d->AddTriangleFilled(point(36,36),point(36,32),point(43,27),white);
    d->AddTriangleFilled(point(43,27),point(36,32),point(31,20),white);
    d->Flags=oldFlags;
    ImGui::Dummy(ImVec2(38,38)); ImGui::SameLine(0,7);
    ImGui::BeginGroup(); ImGui::TextUnformatted("SIN SQUAD"); ImGui::TextDisabled("CS 1.6"); ImGui::EndGroup();
}
static void NavItem(const char* text, int page)
{
    ImGui::PushID(page);
    ImVec2 p=ImGui::GetCursorScreenPos();
    const float w=ImGui::GetContentRegionAvailWidth();
    const bool active=MenuTab==page;
    if(ImGui::InvisibleButton("##nav",ImVec2(w,33))) MenuTab=page;
    ImDrawList* d=ImGui::GetWindowDrawList();
    if(active||ImGui::IsItemHovered())
        d->AddRectFilled(p,ImVec2(p.x+w,p.y+33),ImGui::GetColorU32(Tint(active?.28f:.15f)),6.0f);
    if(active) d->AddRectFilled(ImVec2(p.x,p.y+5),ImVec2(p.x+3,p.y+28),ImGui::GetColorU32(Tint(1)),2.0f);
    const ImU32 col=ImGui::GetColorU32(active?Tint(1):ImVec4(.69f,.65f,.76f,1));
    const float x=p.x+19,y=p.y+16.5f;
    // Consistent line-art icons, drawn without external textures or font glyphs.
    switch(page){
        case 2: d->AddCircle(ImVec2(x,y),6.5f,col,18,1.5f); d->AddCircleFilled(ImVec2(x,y),2,col,12); break;
        case 1: d->AddCircle(ImVec2(x,y),6.5f,col,18,1.5f); d->AddLine(ImVec2(x-9,y),ImVec2(x+9,y),col,1.5f); d->AddLine(ImVec2(x,y-9),ImVec2(x,y+9),col,1.5f); break;
        case 3: d->AddTriangle(ImVec2(x-7,y+6),ImVec2(x+7,y-7),ImVec2(x+2,y+3),col,1.5f); break;
        case 6: {ImVec2 pts[]={ImVec2(x-9,y),ImVec2(x,y-6),ImVec2(x+9,y),ImVec2(x,y+6)};d->AddPolyline(pts,4,col,true,1.5f);d->AddCircleFilled(ImVec2(x,y),2.4f,col,12);break;}
        case 5: d->AddRect(ImVec2(x-7,y-6),ImVec2(x+4,y+5),col,2,ImDrawCornerFlags_All,1.5f);d->AddRect(ImVec2(x-3,y-3),ImVec2(x+7,y+7),col,2,ImDrawCornerFlags_All,1.5f);break;
        case 7: {ImVec2 pts[]={ImVec2(x-7,y+5),ImVec2(x-2,y-5),ImVec2(x+2,y+1),ImVec2(x+7,y-7)};d->AddPolyline(pts,4,col,false,1.6f);break;}
        case 8: d->AddLine(ImVec2(x-6,y+6),ImVec2(x+5,y-5),col,1.5f);d->AddCircle(ImVec2(x-6,y+6),3,col,12,1.5f);d->AddCircle(ImVec2(x+5,y-5),3,col,12,1.5f);break;
        default: d->AddCircle(ImVec2(x,y),7,col,8,1.5f);d->AddCircle(ImVec2(x,y),2.5f,col,12,1.5f);break;
    }
    d->AddText(ImVec2(p.x+37,p.y+(33-ImGui::GetFontSize())*.5f),ImGui::GetColorU32(active?ImGuiCol_Text:ImGuiCol_TextDisabled),text);
    ImGui::PopID();
}
static void NavGroup(const char* name)
{
    ImGui::Dummy(ImVec2(0,7)); ImGui::TextDisabled("%s",name); ImGui::Dummy(ImVec2(0,2));
}
static void DrawInterfaceSettings()
{
    ImGui::TextUnformatted("Interface colors"); ImGui::Separator();
    const char* names[] = { "Violet", "Ice blue", "Crimson", "Silver", "Emerald" };
    const float colors[][3] = { {.655f,.545f,.980f},{.396f,.718f,.976f},{.937f,.384f,.420f},{.796f,.835f,.882f},{.314f,.812f,.635f} };
    static int preset = 0;
    if (ImGui::Combo("##ThemePreset", &preset, names, IM_ARRAYSIZE(names)))
        for(int i=0;i<3;++i) InterfaceAccent[i]=colors[preset][i];
    ImGui::ColorEdit3("Accent", InterfaceAccent, ImGuiColorEditFlags_NoInputs);
    ImGui::TextDisabled("Interface only; independent of existing visual RGB.");
}
static int miscPage = 0;
void DrawMenuWindow()
{
    if (!bShowMenu) return;
    if (MenuTab == 0) MenuTab = 2;
    const ImGuiStyle originalStyle = ImGui::GetStyle();
    ApplyInterfaceTheme();
    if(ss_menu_font) ImGui::PushFont(ss_menu_font);
    // Test-only: select the RGB subpage without generating input events.
    static int lastPage = -1;
    ImVec2 display = ImGui::GetIO().DisplaySize;
    // One window footprint for every page; only the viewport can change it.
    const float width = display.x < 956.0f ? (display.x > 16.0f ? display.x-16.0f : 1.0f) : 940.0f;
    const float height = display.y < 716.0f ? (display.y > 16.0f ? display.y-16.0f : 1.0f) : 700.0f;
    ImGui::SetNextWindowSize(ImVec2(width,height), ImGuiCond_Always);
    ImGui::SetNextWindowPos(ImVec2(display.x/2, display.y/2), ImGuiCond_FirstUseEver, ImVec2(.5f,.5f));
    const bool visible = ImGui::Begin("SIN SQUAD###Menu", NULL, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoScrollbar);
    if (visible)
    {
        ImGui::BeginChild("##Navigation", ImVec2(display.x<700?166.0f:195.0f,0), false, ImGuiWindowFlags_AlwaysUseWindowPadding);
        DrawBrand(); ImGui::Spacing(); ImGui::Separator();
        NavGroup("COMBAT");
        NavItem("Legit",2); NavItem("Rage",1); NavItem("Knifebot",3);
        NavGroup("VISUALS");
        NavItem("Visuals / ESP",6); NavItem("Chams",5);
        NavGroup("TOOLS");
        NavItem("KZ",7); NavItem("Route",8); NavItem("Misc",4);
        ImGui::EndChild(); ImGui::SameLine();
        ImGui::BeginChild("##Content", ImVec2(0,0), false, ImGuiWindowFlags_AlwaysUseWindowPadding);
        if(lastPage != MenuTab){ ImGui::SetScrollY(0.0f); lastPage=MenuTab; }
        ImGui::Dummy(ImVec2(0,3));
        const char* title = "Misc";
        switch(MenuTab) {case 1:title="Rage";break;case 2:title="Legit";break;case 3:title="Knifebot";break;case 5:title="Chams";break;case 6:title="Visuals / ESP";break;case 7:title="KZ";break;case 8:title="Route";break;}
        ImGui::TextDisabled("SIN SQUAD  /  SETTINGS");
        ImGui::Spacing();
        ImGui::TextColored(Tint(1),"%s",title);
        ImGui::TextDisabled(cvar.rage_active ? "Active profile: Rage" : "Active profile: Legit");
        if(ImGui::Button("Legit mode")) { cvar.rage_active=0; ModeChangeDelay=GetTickCount(); }
        ImGui::SameLine(); if(ImGui::Button("Rage mode")) { cvar.rage_active=1; ModeChangeDelay=GetTickCount(); }
        ImGui::Spacing(); ImGui::Separator(); ImGui::Spacing();
        if (MenuTab==1) MenuRage();
        else if (MenuTab==2) MenuLegit();
        else if (MenuTab==3) MenuKnifebot();
        else if (MenuTab==5) {
            MenuChams();
        }
        else if (MenuTab==6) {
            MenuEsp();
        }
        else if (MenuTab==7) MenuKz();
        else if (MenuTab==8) MenuRoute();
        else if (MenuTab==4 || MenuTab==9)
        {
            if (ImGui::Button("General")) miscPage=0;
            ImGui::SameLine(); if(ImGui::Button("Interface")) miscPage=1;
            ImGui::SameLine(); if(ImGui::Button("Visual RGB")) miscPage=2;
            ImGui::SameLine(); if(ImGui::Button("Tools")) miscPage=3;
            if (MenuTab==9) { MenuTab=4; miscPage=2; }
            ImGui::Separator();
            if(miscPage==0) MenuMisc();
            else if(miscPage==1) DrawInterfaceSettings();
            else if(miscPage==2) MenuColor();
            else {
                ImGui::TextDisabled("Modern interface uses a clean cursor and vector icons.");
                if(ImGui::Button("Reload Menu Texture")) loadtexture=true;
                KeyBind(cvar.gui_key,"WND PROC"); HudKeyBind(cvar.gui_key_hud,"HUD Key Event",true);
                if(ImGui::Button("ID Hook")) func_player_toggle();
                ImGui::SameLine(); if(ImGui::Button("Console")) show_app_console=!show_app_console;
                if(ImGui::Button("Save existing settings")) SaveCvar();
            }
        }
        ImGui::EndChild();
    }
    ImGui::End();
    if(ss_menu_font) ImGui::PopFont();
    ImGui::GetStyle() = originalStyle;
}

static void render(int page){MenuTab=page;ImGui::NewFrame();DrawMenuWindow();ImGui::Render();}
static ImGuiWindow* findPart(const char* part){for(int i=0;i<GImGui->Windows.Size;++i){ImGuiWindow* w=GImGui->Windows[i];if(w->Active && strstr(w->Name,part))return w;}return nullptr;}
static void checkCard(const char* part){ImGuiWindow* w=findPart(part);if(!w){fprintf(stderr,"Missing %s\n",part);for(int i=0;i<GImGui->Windows.Size;++i)fprintf(stderr,"%s %d\n",GImGui->Windows[i]->Name,GImGui->Windows[i]->Active);}assert(w);if(w->ScrollbarY)fprintf(stderr,"Unexpected nested scroll: %s height %.1f\n",w->Name,w->Size.y);assert(!w->ScrollbarY);}
int main(){
 ImGui::CreateContext(); ImGuiIO& io=ImGui::GetIO();io.DisplaySize=ImVec2(1280,720);io.DeltaTime=1.0f/60;io.IniFilename=nullptr;
 ImFontConfig fc;fc.SizePixels=15;ss_menu_font=io.Fonts->AddFontDefault(&fc);unsigned char* pix;int w,h;io.Fonts->GetTexDataAsRGBA32(&pix,&w,&h);
 const char* checks[][2]={{"Knifebot - General","/Empty"},{"Kz - General","Kz2 - General"},{"Route - General","Route Record - General"},{"Color - General","Color2"}};
 const int pages[]={3,7,8,4};
 for(int res=0;res<2;++res){io.DisplaySize=res?ImVec2(640,480):ImVec2(1280,720);ImVec2 first;
  for(int page=1;page<=8;++page){for(int f=0;f<3;++f)render(page);auto* root=ImGui::FindWindowByName("SIN SQUAD###Menu");assert(root);if(page==1)first=root->Size;else assert(first.x==root->Size.x && first.y==root->Size.y);}
  for(int i=0;i<4;++i){miscPage=2;for(int f=0;f<4;++f)render(pages[i]);checkCard(checks[i][0]);checkCard(checks[i][1]);}
  for(int category=0;category<6;++category){cvar.menu_legit_global_section=category;cvar.menu_legit_sub_section=999;render(2);assert(cvar.menu_legit_sub_section==0);}
 }
 ImGui::DestroyContext();puts("PASS: static window footprint across all tabs, requested panels without nested vertical scrollbars at 1280x720 and 640x480, six category bounds checks");
}
