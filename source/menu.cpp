#include "client.h"
#include "native_visual_preview.h"

extern ImFont* ss_menu_font;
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

void Menutabs(int tab, int texture, bool sameline)
{
	static float RotateImage = 0.0f;
	static float RotateButton = 0.0f;
	static float RotateReset = 0.0f;
	static DWORD Tickcount = 0;
	static DWORD Tickcheck = 0;
	if (cvar.gui_menu_button_spin)
	{
		if (GetTickCount() - Tickcount >= 1)
		{
			if (Tickcheck != Tickcount)
			{
				RotateImage += 0.001f * cvar.gui_menu_button_spin;
				RotateButton += (0.001f * (M_PI * 2)) * cvar.gui_menu_button_spin;
				RotateReset += (0.001f * (M_PI * 2)) * cvar.gui_menu_button_spin;
				Tickcheck = Tickcount;
			}
			Tickcount = GetTickCount();
		}

		if (RotateReset / (M_PI * 2) > 1.0f || RotateReset / (M_PI * 2) < -1.0f)
		{
			RotateImage = 0.0f;
			RotateButton = M_PI * 2 / 4;
			RotateReset = 0.0f;
		}
	}
	else
	{
		RotateImage = 0.0f;
		RotateButton = M_PI * 2 / 4;
		RotateReset = 0.0f;
	}

	if (MenuTab == tab)
	{
		ImRotateStart();
		if (sameline) ImGui::SameLine();
		if (ImGui::ImageButton((GLuint*)texture_id[texture], ImVec2(42, 44), ImVec2(0, 0.0f + RotateImage), ImVec2(1, 1.0f + RotateImage)))MenuTab = 0;
		ImRotateEnd(RotateButton);
	}
	else
	{
		if (sameline) ImGui::SameLine();
		if (ImGui::ImageButton((GLuint*)texture_id[texture], ImVec2(42, 44)))
		{
			MenuTab = tab;
			RotateImage = 0.0f;
			RotateButton = M_PI * 2 / 4;
			RotateReset = 0.0f;
		}
	}
}

void ImageBorder(int from, int to)
{
	static float RotateImage = 0.0f;
	static DWORD Tickcount = 0;
	static DWORD Tickcheck = 0;
	if (cvar.gui_menu_image_spin)
	{
		if (GetTickCount() - Tickcount >= 1)
		{
			if (Tickcheck != Tickcount)
			{
				RotateImage += 0.001f * cvar.gui_menu_image_spin;
				Tickcheck = Tickcount;
			}
			Tickcount = GetTickCount();
		}

		if (RotateImage > 1.0f || RotateImage < -1.0f)
			RotateImage = 0.0f;
	}
	else
		RotateImage = 0.0f;

	float xfrom = ImGui::GetCurrentWindow()->Pos.x;
	float xto = ImGui::GetCurrentWindow()->Pos.x + ImGui::GetCurrentWindow()->Size.x;
	const ImRect bb(ImVec2(xfrom, ImGui::GetCurrentWindow()->DC.CursorPos.y + from), ImVec2(xto, ImGui::GetCurrentWindow()->DC.CursorPos.y + to));
	if (cvar.gui_menu_image)ImGui::GetWindowDrawList()->AddImage((GLuint*)texture_id[MENUBACK], ImVec2(bb.Min.x, bb.Min.y), ImVec2(bb.Max.x, bb.Max.y), ImVec2(0.0f + RotateImage, 0), ImVec2(1.0f + RotateImage, 1));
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

void KeyBind(float& key, char* keyname)
{
	bool clicked = false;
	char str[256];

	if (key == -2)
	{
		for (unsigned int i = 0; i < 255; i++)
		{
			if (keys[i])
			{
				if (i == VK_ESCAPE || i == VK_LBUTTON || i == cvar.gui_key)
				{
					key = -2;
					break;
				}
				key = i;
			}
		}
	}

	if (key == -1)
	{
		ImVec4 prevColor = ImGui::GetStyle().Colors[ImGuiCol_Text];
		ImGui::GetStyle().Colors[ImGuiCol_Text] = ImVec4(1.0f, 0.0f, 0.0f, 1.0f);
		sprintf(str, "[No key]##%s", keyname);
		if (ImGui::Button(str))
			clicked = true;
		ImGui::GetStyle().Colors[ImGuiCol_Text] = prevColor;
		if (keyname != NULL)ImGui::SameLine();
		if (keyname != NULL)ImGui::Text(keyname);
	}
	else if (key == -2)
	{
		ImVec4 prevColor = ImGui::GetStyle().Colors[ImGuiCol_Text];
		ImGui::GetStyle().Colors[ImGuiCol_Text] = ImVec4(1.0f, 1.0f, 0.0f, 1.0f);
		sprintf(str, "[Press key]##%s", keyname);
		if (ImGui::Button(str))
			clicked = true;
		ImGui::GetStyle().Colors[ImGuiCol_Text] = prevColor;
		if (keyname != NULL)ImGui::SameLine();
		if (keyname != NULL)ImGui::Text(keyname);
	}
	else
	{
		ImVec4 prevColor = ImGui::GetStyle().Colors[ImGuiCol_Text];
		ImGui::GetStyle().Colors[ImGuiCol_Text] = ImVec4(0.0f, 1.0f, 0.0f, 1.0f);
		sprintf(str, "[%s]##%s", GetKeyName((int)key).c_str(), keyname);
		if (ImGui::Button(str))
			clicked = true;
		ImGui::GetStyle().Colors[ImGuiCol_Text] = prevColor;
		if (keyname != NULL)ImGui::SameLine();
		if (keyname != NULL)ImGui::Text(keyname);
	}

	if (clicked)
	{
		if (key == -1)
			key = -2;
		else
			key = -1;
	}
}

void HudKeyBind(float& key, char* keyname, bool menukey)
{
	bool clicked = false;
	char str[256];

	if (key == -2)
	{
		for (unsigned int i = 0; i < 255; i++)
		{
			if (keysmenu[i])
			{
				if (i == K_ESCAPE || i == cvar.gui_key_hud)
				{
					key = -2;
					break;
				}
				if (menukey && i == K_MOUSE1)
				{
					key = -2;
					break;
				}
				key = i;
			}
		}
	}

	if (key == -1)
	{
		ImVec4 prevColor = ImGui::GetStyle().Colors[ImGuiCol_Text];
		ImGui::GetStyle().Colors[ImGuiCol_Text] = ImVec4(1.0f, 0.0f, 0.0f, 1.0f);
		sprintf(str, "[No key]##%s", keyname);
		if (ImGui::Button(str))
			clicked = true;
		ImGui::GetStyle().Colors[ImGuiCol_Text] = prevColor;
		if (keyname != NULL)ImGui::SameLine();
		if (keyname != NULL)ImGui::Text(keyname);
	}
	else if (key == -2)
	{
		ImVec4 prevColor = ImGui::GetStyle().Colors[ImGuiCol_Text];
		ImGui::GetStyle().Colors[ImGuiCol_Text] = ImVec4(1.0f, 1.0f, 0.0f, 1.0f);
		sprintf(str, "[Press key]##%s", keyname);
		if (ImGui::Button(str))
			clicked = true;
		ImGui::GetStyle().Colors[ImGuiCol_Text] = prevColor;
		if (keyname != NULL)ImGui::SameLine();
		if (keyname != NULL)ImGui::Text(keyname);
	}
	else
	{
		ImVec4 prevColor = ImGui::GetStyle().Colors[ImGuiCol_Text];
		ImGui::GetStyle().Colors[ImGuiCol_Text] = ImVec4(0.0f, 1.0f, 0.0f, 1.0f);
		sprintf(str, "[%s]##%s", KeyEventToChar(key), keyname);
		if (ImGui::Button(str))
			clicked = true;
		ImGui::GetStyle().Colors[ImGuiCol_Text] = prevColor;
		if (keyname != NULL)ImGui::SameLine();
		if (keyname != NULL)ImGui::Text(keyname);
	}

	if (clicked)
	{
		if (key == -1)
			key = -2;
		else
			key = -1;
	}
}

int CheckWeapon(float global, float sub)
{
	if (global == 0 && (sub == 0 || sub == 1 || sub == 2 || sub == 3 || sub == 4 || sub == 5))
	{
		if (sub == 0)
			return WEAPON_GLOCK18;
		if (sub == 1)
			return WEAPON_P228;
		if (sub == 2)
			return WEAPON_DEAGLE;
		if (sub == 3)
			return WEAPON_ELITE;
		if (sub == 4)
			return WEAPON_FIVESEVEN;
		if (sub == 5)
			return WEAPON_USP;
	}
	else if (global == 1 && (sub == 0 || sub == 1 || sub == 2 || sub == 3))
	{
		if (sub == 0)
			return WEAPON_AWP;
		if (sub == 1)
			return WEAPON_SCOUT;
		if (sub == 2)
			return WEAPON_G3SG1;
		if (sub == 3)
			return WEAPON_SG550;
	}
	else if (global == 2 && (sub == 0 || sub == 1 || sub == 2 || sub == 3 || sub == 4 || sub == 5))
	{
		if (sub == 0)
			return WEAPON_M4A1;
		if (sub == 1)
			return WEAPON_GALIL;
		if (sub == 2)
			return WEAPON_FAMAS;
		if (sub == 3)
			return WEAPON_AUG;
		if (sub == 4)
			return WEAPON_AK47;
		if (sub == 5)
			return WEAPON_SG552;
	}
	else if (global == 3 && (sub == 0 || sub == 1))
	{
		if (sub == 0)
			return WEAPON_XM1014;
		if (sub == 1)
			return WEAPON_M3;
	}
	else if (global == 4 && sub == 0)
	{
		if (sub == 0)
			return WEAPON_M249;
	}
	else if (global == 5 && (sub == 0 || sub == 1 || sub == 2 || sub == 3 || sub == 4))
	{
		if (sub == 0)
			return WEAPON_TMP;
		if (sub == 1)
			return WEAPON_P90;
		if (sub == 2)
			return WEAPON_MP5N;
		if (sub == 3)
			return WEAPON_MAC10;
		if (sub == 4)
			return WEAPON_UMP45;
	}
	else return 0;
}

void CheckSubSection(float& global, float& sub)
{
	if (global == 0 && sub > 5)
		sub = 5;
	if (global == 1 && sub > 3)
		sub = 3;
	if (global == 2 && sub > 5)
		sub = 5;
	if (global == 3 && sub > 1)
		sub = 1;
	if (global == 4 && sub > 0)
		sub = 0;
	if (global == 5 && sub > 4)
		sub = 4;
}

void MenuRage()
{
	ImGui::BeginChild("Aimbot - General", PanelSize(400.0f), true);
	{
		ImGui::Text("Rage Aimbot"), ImGui::Separator();

		ImGui::Checkbox("Activate", &cvar.rage_active);
		ImGui::Checkbox("Aim Team", &cvar.rage_team);
		ImGui::Checkbox("Auto Fire", &cvar.rage_auto_fire);
		HudKeyBind(cvar.rage_auto_fire_key, "Auto Fire Key", false); ImGui::SameLine(); ShowHelpMarker("Only working in game");
		ImGui::Checkbox("Perfect Silent", &cvar.rage_perfect_silent);
		ImGui::Checkbox("Silent Aim", &cvar.rage_silent);
		ImGui::Checkbox("Shield Attack", &cvar.rage_shield_attack);
		ImGui::Checkbox("Wall", &cvar.rage_wall);
		SliderFloat("Fov", &cvar.rage_fov, 0.f, 360.f, "Fov: %.1f");
		ImGui::Text("Target Selection");
		const char* listbox_target[] = { "Field Of View", "Distance", "Cycle" };
		ComboBox("Target Selection", &cvar.rage_target_selection, listbox_target, IM_ARRAYSIZE(listbox_target), 3);
		ImGui::Text("Target Hitbox");
		const char* listbox_hitbox[] = { "Head", "Chest", "Stomach", "Waist", "All", "Vital" };
		ComboBox("Target Hitbox", &cvar.rage_hitbox, listbox_hitbox, IM_ARRAYSIZE(listbox_hitbox), 6);
		ImGui::Text("Target Multi Hitbox");
		const char* listbox_multi[] = { "None", "Only Head", "Below Head", "All" };
		ComboBox("Multi Hitbox", &cvar.rage_multipoint, listbox_multi, IM_ARRAYSIZE(listbox_multi), 4);
		ImGui::Text("Knife Attack Method");
		const char* listbox_knife[] = { "Slash", "Stab" };
		ComboBox("Knife Attack Method", &cvar.rage_knife_attack, listbox_knife, IM_ARRAYSIZE(listbox_knife), 2);
	}
	ImGui::EndChild();

	Spacing();

	ImGui::BeginChild("Aimbot - Other", PanelSize(400.0f), true);
	{
		ImGui::Text("Rage Weapon Settings"); ImGui::Separator();

		ImGui::Text("Select Weapon");
		const char* listbox_edge[] = { "Pistol", "Sniper", "Rifle", "Shotgun", "Machine Gun", "Submachine Gun" };
		ComboBox("Section", &cvar.menu_rage_global_section, listbox_edge, IM_ARRAYSIZE(listbox_edge), 6);

		CheckSubSection(cvar.menu_rage_global_section, cvar.menu_rage_sub_section);
		
		if (cvar.menu_rage_global_section == 0)
		{
			const char* listbox_sub1[] = { "GLOCK18", "P228", "DEAGLE", "ELITE", "FIVESEVEN", "USP" };
			ComboBox("Weapon", &cvar.menu_rage_sub_section, listbox_sub1, IM_ARRAYSIZE(listbox_sub1), 6);
		}
		else if (cvar.menu_rage_global_section == 1)
		{
			const char* listbox_sub2[] = { "AWP", "SCOUT", "G3SG1", "SG550" };
			ComboBox("Weapon", &cvar.menu_rage_sub_section, listbox_sub2, IM_ARRAYSIZE(listbox_sub2), 4);
		}
		else if (cvar.menu_rage_global_section == 2)
		{
			const char* listbox_sub3[] = { "M4A1", "GALIL", "FAMAS", "AUG", "AK47", "SG552" };
			ComboBox("Weapon", &cvar.menu_rage_sub_section, listbox_sub3, IM_ARRAYSIZE(listbox_sub3), 6);
		}
		else if (cvar.menu_rage_global_section == 3)
		{
			const char* listbox_sub4[] = { "XM1014", "M3" };
			ComboBox("Weapon", &cvar.menu_rage_sub_section, listbox_sub4, IM_ARRAYSIZE(listbox_sub4), 2);
		}
		else if (cvar.menu_rage_global_section == 4)
		{
			const char* listbox_sub5[] = { "M249" };
			ComboBox("Weapon", &cvar.menu_rage_sub_section, listbox_sub5, IM_ARRAYSIZE(listbox_sub5), 1);
		}
		else if (cvar.menu_rage_global_section == 5)
		{
			const char* listbox_sub6[] = { "TMP", "P90", "MP5N", "MAC10", "UMP45" };
			ComboBox("Weapon", &cvar.menu_rage_sub_section, listbox_sub6, IM_ARRAYSIZE(listbox_sub6), 5);
		}
		if (CheckWeapon(cvar.menu_rage_global_section, cvar.menu_rage_sub_section))
		{
			ImGui::Text("Adjust Delay");
			SliderFloat("Shot Delay", &cvar.rage[CheckWeapon(cvar.menu_rage_global_section, cvar.menu_rage_sub_section)].rage_delay_shot, 0.f, 1000.f, "Shot Delay: %.0fms");

			const char* listbox_count[] = { "Count", "Random" };
			ComboBox("Shot Type", &cvar.rage[CheckWeapon(cvar.menu_rage_global_section, cvar.menu_rage_sub_section)].rage_shot_type, listbox_count, IM_ARRAYSIZE(listbox_count), 2);
			if (!cvar.rage[CheckWeapon(cvar.menu_rage_global_section, cvar.menu_rage_sub_section)].rage_shot_type) SliderFloat("Shot Count", &cvar.rage[CheckWeapon(cvar.menu_rage_global_section, cvar.menu_rage_sub_section)].rage_shot_count, 1.f, 5.f, "Shot Count: %.0f");
			if (cvar.rage[CheckWeapon(cvar.menu_rage_global_section, cvar.menu_rage_sub_section)].rage_shot_type) SliderFloat("Random Max", &cvar.rage[CheckWeapon(cvar.menu_rage_global_section, cvar.menu_rage_sub_section)].rage_random_max, 2.f, 5.f, "Random Max: %.0f");
			ImGui::Text("Adjust Recoil");
			SliderFloat("Recoil", &cvar.rage[CheckWeapon(cvar.menu_rage_global_section, cvar.menu_rage_sub_section)].rage_recoil, 0.f, 2.f, "Recoil: %.4f");
			ImGui::Text("Adjust Spread Method");
			const char* listbox_spread[] = { "Pitch / Yaw", "Roll" };
			ComboBox("Remove Spread Method", &cvar.rage_nospread_method, listbox_spread, IM_ARRAYSIZE(listbox_spread), 2);
		}
		ImGui::Separator();
	}
	ImGui::EndChild();

	ImGui::BeginChild("Aimbot - Fakelag", PanelSize(319.0f), true);
	{
		ImGui::Text("Fake Lag"), ImGui::Separator();

		ImGui::Checkbox("Activate", &cvar.fakelag_active);
		ImGui::Checkbox("Fake Lag While Shooting", &cvar.fakelag_while_shooting);
		const char* listbox_type[] = { "Dynamic", "Maximum", "Flucture", "Break Lag Compensation" };
		ComboBox("Fakelag Type", &cvar.fakelag_type, listbox_type, IM_ARRAYSIZE(listbox_type), 4);
		const char* listbox_move[] = { "On Land", "On Move", "In Air", "All" };
		ComboBox("Fakelag Move", &cvar.fakelag_move, listbox_move, IM_ARRAYSIZE(listbox_move), 4);
		SliderFloat("Variance", &cvar.fakelag_variance, 0.f, 100.f, "Variance: %.0f");
		SliderFloat("Limit", &cvar.fakelag_limit, 0.f, 30.f, "Limit: %.0f");
		ImGui::Separator();
	}
	ImGui::EndChild();

	Spacing();

	ImGui::BeginChild("Aimbot - Anti-Aimbot", PanelSize(319.0f), true);
	{
		ImGui::Text("Anti Aim"), ImGui::Separator();

		ImGui::Text("Pitch");
		const char* listbox_pitch[] = { "None", "Fakedown", "Random" };
		ComboBox("Pitch", &cvar.aa_pitch, listbox_pitch, IM_ARRAYSIZE(listbox_pitch), 3);
		ImGui::Text("Yaw");
		const char* listbox_yaw[] = { "None", "180", "180 Jitter", "Spin", "Jitter", "Sideways", "Random", "Static" };
		ComboBox("Yaw", &cvar.aa_yaw, listbox_yaw, IM_ARRAYSIZE(listbox_yaw), 8);
		ImGui::Text("Yaw While Running");
		const char* listbox_yawrun[] = { "None", "180", "180 Jitter", "Spin", "Jitter", "Sideways", "Random", "Static" };
		ComboBox("Yaw While Running", &cvar.aa_yaw_while_running, listbox_yawrun, IM_ARRAYSIZE(listbox_yawrun), 8);
		SliderFloat("Static Yaw", &cvar.aa_yaw_static, -180.f, 180.f, "Static Yaw: %.0f");
		ImGui::Text("Roll");
		const char* listbox_roll[] = { "None", "180", "180 Jitter", "Spin", "Jitter", "Sideways", "Random", "Static" };
		ComboBox("Roll", &cvar.aa_roll, listbox_roll, IM_ARRAYSIZE(listbox_roll), 8);
		ImGui::Text("Roll While Running");
		const char* listbox_rollrun[] = { "None", "180", "180 Jitter", "Spin", "Jitter", "Sideways", "Random", "Static" };
		ComboBox("Roll While Running", &cvar.aa_roll_while_running, listbox_rollrun, IM_ARRAYSIZE(listbox_rollrun), 8);
		SliderFloat("Static Roll", &cvar.aa_roll_static, -180.f, 180.f, "Static Roll: %.0f");
		const char* listbox_edge[] = { "None", "Standing", "In Move", "All", "All + Fake" };
		ImGui::Text("Edge");
		ComboBox("Edge", &cvar.aa_edge, listbox_edge, IM_ARRAYSIZE(listbox_edge), 5);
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

	if (CheckWeapon(cvar.menu_legit_global_section, cvar.menu_legit_sub_section))
	{
		ImGui::BeginChild("Legit - General", PanelSize(464.0f), true);
		{
			ImGui::Text("Legit Aimbot"), ImGui::Separator();

			ImGui::Checkbox("Activate", &cvar.legit[CheckWeapon(cvar.menu_legit_global_section, cvar.menu_legit_sub_section)].active);
			ImGui::Checkbox("Aim Team", &cvar.legit_team);
			ImGui::Checkbox("Humanize", &cvar.legit[CheckWeapon(cvar.menu_legit_global_section, cvar.menu_legit_sub_section)].humanize);
			ImGui::Checkbox("Perfect Silent", &cvar.legit[CheckWeapon(cvar.menu_legit_global_section, cvar.menu_legit_sub_section)].perfect_silent);
			ImGui::Checkbox("Head Hitbox", &cvar.legit[CheckWeapon(cvar.menu_legit_global_section, cvar.menu_legit_sub_section)].head);
			ImGui::Checkbox("Chest Hitbox", &cvar.legit[CheckWeapon(cvar.menu_legit_global_section, cvar.menu_legit_sub_section)].chest);
			ImGui::Checkbox("Waist Hitbox", &cvar.legit[CheckWeapon(cvar.menu_legit_global_section, cvar.menu_legit_sub_section)].waist);
			ImGui::Checkbox("All Other Hitbox", &cvar.legit[CheckWeapon(cvar.menu_legit_global_section, cvar.menu_legit_sub_section)].all);
			SliderFloat("Auto Speed", &cvar.legit[CheckWeapon(cvar.menu_legit_global_section, cvar.menu_legit_sub_section)].speed, 0.f, 100.f, "Auto Speed: %.0f%%");
			SliderFloat("Attack Speed", &cvar.legit[CheckWeapon(cvar.menu_legit_global_section, cvar.menu_legit_sub_section)].speed_in_attack, 0.f, 100.f, "Attack Speed: %.0f%%");
			SliderFloat("Block Attack", &cvar.legit[CheckWeapon(cvar.menu_legit_global_section, cvar.menu_legit_sub_section)].block_attack_after_kill, 0.f, 1000.f, "Block Attack: %.0fms");
			SliderFloat("Maximum FOV", &cvar.legit[CheckWeapon(cvar.menu_legit_global_section, cvar.menu_legit_sub_section)].fov, 0.f, 45.f, "Maximum FOV: %.0f");
			SliderFloat("Recoil Pitch", &cvar.legit[CheckWeapon(cvar.menu_legit_global_section, cvar.menu_legit_sub_section)].recoil_compensation_pitch, 0.f, 100.f, "Recoil Pitch: %.0f%%");
			SliderFloat("Recoil Yaw", &cvar.legit[CheckWeapon(cvar.menu_legit_global_section, cvar.menu_legit_sub_section)].recoil_compensation_yaw, 0.f, 100.f, "Recoil Yaw: %.0f%%");
			SliderFloat("Recoil Compensate", &cvar.legit[CheckWeapon(cvar.menu_legit_global_section, cvar.menu_legit_sub_section)].recoil_compensation_after_shots_fired, 0.f, 10.f, "Recoil Compensate: %.0f");
			SliderFloat("Speed Scale FOV", &cvar.legit[CheckWeapon(cvar.menu_legit_global_section, cvar.menu_legit_sub_section)].speed_scale_fov, 0.f, 100.f, "Speed Scale FOV: %.0f%%");
			SliderFloat("Shot Delay", &cvar.legit[CheckWeapon(cvar.menu_legit_global_section, cvar.menu_legit_sub_section)].reaction_time, 0.f, 1000.f, "Shot Delay: %.0fms");
			ImGui::Text("Accuracy Boost");
			const char* listbox_accuracy[] = { "None", "Aiming", "Recoil", "Recoil / Spread" };
			ComboBox("Accuracy Boost", &cvar.legit[CheckWeapon(cvar.menu_legit_global_section, cvar.menu_legit_sub_section)].accuracy, listbox_accuracy, IM_ARRAYSIZE(listbox_accuracy), 4);
		}
		ImGui::EndChild();

		Spacing();

		ImGui::BeginChild("Aimbot - Trigger", PanelSize(464.0f), true);
		{
			ImGui::Text("Trigger Aimbot"), ImGui::Separator();

			ImGui::Checkbox("Activate", &cvar.legit[CheckWeapon(cvar.menu_legit_global_section, cvar.menu_legit_sub_section)].trigger_active);
			ImGui::Checkbox("Aim Team", &cvar.legit_trigger_team);
			ImGui::Checkbox("Head Hitbox", &cvar.legit[CheckWeapon(cvar.menu_legit_global_section, cvar.menu_legit_sub_section)].trigger_head);
			ImGui::Checkbox("Chest Hitbox", &cvar.legit[CheckWeapon(cvar.menu_legit_global_section, cvar.menu_legit_sub_section)].trigger_chest);
			ImGui::Checkbox("Waist Hitbox", &cvar.legit[CheckWeapon(cvar.menu_legit_global_section, cvar.menu_legit_sub_section)].trigger_waist);
			ImGui::Checkbox("All Other Hitbox", &cvar.legit[CheckWeapon(cvar.menu_legit_global_section, cvar.menu_legit_sub_section)].trigger_all);
			ImGui::Checkbox("Only Zoom", &cvar.legit_trigger_only_zoom);
			ImGui::Checkbox("Wall", &cvar.legit[CheckWeapon(cvar.menu_legit_global_section, cvar.menu_legit_sub_section)].trigger_wall);
			HudKeyBind(cvar.legit_trigger_key, "Trigger Key", false); ImGui::SameLine(); ShowHelpMarker("Only working in game");
			ImGui::Text("Accuracy Boost");
			const char* listbox_accuracy[] = { "None", "Recoil", "Recoil / Spread" };
			ComboBox("Accuracy Boost", &cvar.legit[CheckWeapon(cvar.menu_legit_global_section, cvar.menu_legit_sub_section)].trigger_accuracy, listbox_accuracy, IM_ARRAYSIZE(listbox_accuracy), 3);
			ImGui::Separator();
			ImGui::Text("Adjust Delay");
			SliderFloat("Shot Delay", &cvar.legit[CheckWeapon(cvar.menu_legit_global_section, cvar.menu_legit_sub_section)].trigger_delay_shot, 0.f, 1000.f, "Shot Delay: %.0fms");
			const char* listbox_count[] = { "Count", "Random" };
			ComboBox("Shot Type", &cvar.legit[CheckWeapon(cvar.menu_legit_global_section, cvar.menu_legit_sub_section)].trigger_shot_type, listbox_count, IM_ARRAYSIZE(listbox_count), 2);
			if (!cvar.legit[CheckWeapon(cvar.menu_legit_global_section, cvar.menu_legit_sub_section)].trigger_shot_type) SliderFloat("Shot Count", &cvar.legit[CheckWeapon(cvar.menu_legit_global_section, cvar.menu_legit_sub_section)].trigger_shot_count, 1.f, 5.f, "Shot Count: %.0f");
			if (cvar.legit[CheckWeapon(cvar.menu_legit_global_section, cvar.menu_legit_sub_section)].trigger_shot_type) SliderFloat("Random Max", &cvar.legit[CheckWeapon(cvar.menu_legit_global_section, cvar.menu_legit_sub_section)].trigger_random_max, 2.f, 5.f, "Random Max: %.0f");
			ImGui::Separator();
			ImGui::Text("Other Legit/Trigger");
			ImGui::Checkbox("Fast Zoom", &cvar.legit_fast_zoom);
			ImGui::Separator();
		}
		ImGui::EndChild();
	}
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

void MenuMisc()
{
	ImGui::BeginChild("Misc - General", PanelSize(215.0f), true);
	{
		ImGui::Text("General settings"), ImGui::Separator();

		ImGui::Checkbox("Debug Bypass Valid", &cvar.bypass_valid_blockers);
		ImGui::Checkbox("Debug Bypass Trace", &cvar.bypass_trace_blockers);
		ImGui::Checkbox("Display My Weapon Name", &cvar.misc_weapon_local);
		ImGui::Checkbox("Change STEAM ID", &cvar.misc_steamid);
		ImGui::Checkbox("Clean Snapshot", &cvar.misc_snapshot);
		SliderFloat("Snapshot Time", &cvar.misc_snapshot_time, 1.f, 60.f, "Snapshot Time: %.0f sec");
		ImGui::Separator();
	}
	ImGui::EndChild();

	Spacing();

	ImGui::BeginChild("Misc - General2", PanelSize(215.0f), true);
	{
		ImGui::Text("Chat and radio"), ImGui::Separator();

		ImGui::Checkbox("Gui Chat", &cvar.gui_chat);
		HudKeyBind(cvar.gui_chat_key,"Gui Chat Key", false); ImGui::SameLine(); ShowHelpMarker("Only working in game");
		HudKeyBind(cvar.gui_chat_key_team,"Chat Key Team", false); ImGui::SameLine(); ShowHelpMarker("Only working in game");
		ImGui::Checkbox("Quick Change", &cvar.misc_quick_change);
		HudKeyBind(cvar.misc_quick_change_key, "Quick Change Key", false); ImGui::SameLine(); ShowHelpMarker("Only working in game");
		ImGui::Separator();
		ImGui::Text("Radio");
		const char* listbox_radio[] = { "Radio Off","PulseEDM Dance Music","Hard Style","Big Fm","Big Fm Deutsch Rap","Radio Record","Record Dubstep","Record Hardstyle","Record Dancecore","Anison FM" };
		if (ComboBox("Radio Channel.", &cvar.gui_radio, listbox_radio, IM_ARRAYSIZE(listbox_radio), 10))channelchange = true;
		SliderFloat("Radio Volume", &cvar.gui_radio_volume, 0.f, 100.f, "Radio Volume: %.0f");
	}
	ImGui::EndChild();
}

void MenuChams()
{
	ImGui::BeginChild("Chams - General", PanelSize(276.0f), true);
	{
		ImGui::Text("Chams"), ImGui::Separator();

		ImGui::Text("Player");
		ImGui::Checkbox("Glow", &cvar.chams_player_glow);
		ImGui::Checkbox("Wall", &cvar.chams_player_wall);
		const char* listbox_player[] = { "None", "Material", "Texture", "Flat" };
		ComboBox("Player.", &cvar.chams_player, listbox_player, IM_ARRAYSIZE(listbox_player), 4);
		ImGui::Separator();
		ImGui::Text("View Model");
		ImGui::Checkbox("Glow##3", &cvar.chams_view_model_glow);
		const char* listbox_weapon[] = { "None", "Material", "Texture", "Flat" };
		ComboBox("View Model.", &cvar.chams_view_model, listbox_weapon, IM_ARRAYSIZE(listbox_weapon), 4);
		ImGui::Separator();
		ImGui::Text("World");
		ImGui::Checkbox("Glow##4", &cvar.chams_world_glow);
		ImGui::Checkbox("Wall##3", &cvar.chams_world_wall);
		const char* listbox_world[] = { "None", "Material", "Texture", "Flat" };
		ComboBox("World.", &cvar.chams_world, listbox_world, IM_ARRAYSIZE(listbox_world), 4);
	}
	ImGui::EndChild();

	Spacing();

	ImGui::BeginChild("Skeleton - General", PanelSize(276.0f), true);
	{
		ImGui::Text("Skeleton"), ImGui::Separator();
		
		ImGui::Text("Player");
		ImGui::Checkbox("Bone", &cvar.skeleton_player_bone);
		ImGui::Checkbox("HitBox", &cvar.skeleton_player_hitbox);
		const char* listbox_skeleton_model[] = { "None", "Draw Bones", "Draw Hulls" };
		ComboBox("Player.", &cvar.skeleton_models, listbox_skeleton_model, IM_ARRAYSIZE(listbox_skeleton_model), 3);
		ImGui::Separator();
		ImGui::Text("View Model");
		ImGui::Checkbox("Bone##1", &cvar.skeleton_view_model_bone);
		ImGui::Checkbox("HitBox##1", &cvar.skeleton_view_model_hitbox);
		ImGui::Checkbox("No Hands", &cvar.visual_no_hands);
		ImGui::Separator();
		ImGui::Text("World");
		ImGui::Checkbox("Bone##2", &cvar.skeleton_world_bone);
		ImGui::Checkbox("Hitbox##2", &cvar.skeleton_world_hitbox);
	}
	ImGui::EndChild();
}

void MenuEsp()
{
	ImGui::BeginChild("Visual - General", PanelSize(529.0f), true);
	{
		ImGui::Text("Visual"), ImGui::Separator();

		ImGui::Text("Player");
		ImGui::Checkbox("Box", &cvar.visual_box);
		ImGui::Checkbox("Headshot Mark", &cvar.visual_headshot_mark);
		ImGui::Checkbox("Health Bar", &cvar.visual_health);
		ImGui::Checkbox("Kill Lightning", &cvar.visual_kill_lightning);
		ImGui::Checkbox("Kill Sound", &cvar.visual_kill_sound);
		ImGui::Checkbox("Lambert", &cvar.visual_lambert);
		ImGui::Checkbox("Name", &cvar.visual_name);
		ImGui::Checkbox("Radar", &cvar.visual_radar);
		ImGui::Checkbox("Reload", &cvar.visual_reload_bar);
		ImGui::Checkbox("Sound", &cvar.visual_sound);
		ImGui::Checkbox("Vip", &cvar.visual_vip);
		ImGui::Checkbox("Visual Team", &cvar.visual_visual_team);
		ImGui::Checkbox("Wall", &cvar.visual_wall);
		ImGui::Checkbox("Weapon Name", &cvar.visual_weapon);
		ImGui::Checkbox("Weapon Model", &cvar.visual_weapon_model);
		ImGui::Separator();
		ImGui::Text("Third Person");
		ImGui::Checkbox("Chase", &cvar.visual_chase_cam);
		ImGui::Separator();
		ImGui::Text("Other");
		ImGui::Checkbox("Crosshair", &cvar.visual_crosshair);
		ImGui::Checkbox("Grenade Trajectory", &cvar.visual_grenade_trajectory);
		ImGui::Checkbox("Skin", &cvar.visual_skins);
	}
	ImGui::EndChild();

	Spacing();

	ImGui::BeginChild("Visual - Other", PanelSize(529.0f), true);
	{
		ImGui::Text("Visual Adjust"), ImGui::Separator();

		SliderFloat("Alpha Color All", &cvar.visual_alpha, 0.f, 1.f, "Alpha Color All: %.2f");
		ImGui::Separator();
		ImGui::Text("Player");
		SliderFloat("Box Height", &cvar.visual_box_height, 0.05f, 1.f, "Box Height: %.2f");
		SliderFloat("Box Width", &cvar.visual_box_width, 0.05f, 1.f, "Box Width: %.2f");
		SliderFloat("Box Top", &cvar.visual_box_size_top, 1.f, 100.f, "Box Top: %.0f");
		SliderFloat("Box Bot", &cvar.visual_box_size_bot, 1.f, 100.f, "Box Bot: %.0f");
		SliderFloat("Kill Volume", &cvar.visual_kill_volume, 0.f, 100.f, "Kill Volume: %.0f");
		SliderFloat("Radar Size", &cvar.visual_radar_size, 25.f, 100.f, "Radar Size: %.0f");
		SliderFloat("Rounding", &cvar.visual_rounding, 0.f, 5.f, "Rounding: %.0f");
		ImGui::Separator();
		ImGui::Text("Third Person");
		SliderFloat("Chase Back", &cvar.visual_chase_back, 100.f, 1000.f, "Chase Back: %.0f");
		SliderFloat("Chase Up", &cvar.visual_chase_up, 16.f, 500.f, "Chase Up: %.0f");
		ImGui::Separator();
		ImGui::Text("Other");
		SliderFloat("Crosshair Offset", &cvar.visual_crosshair_offset, 0.f, 25.f, "Crosshair Offset: %.0f");
		SliderFloat("Crosshair Spin Speed", &cvar.visual_crosshair_spin, -10.f, 10.f, "Crosshair Spin: %.1f");
		SliderFloat("Custom FOV", &cvar.visual_custom_fov, 45.f, 150.f, "FOV: %.0f");
		SliderFloat("No Flash", &cvar.visual_rem_flash, 0.f, 255.f, "No Flash: %.0f%%");
		ImGui::Separator();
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
void DrawMenuWindow()
{
    if (!bShowMenu) return;
    if (MenuTab == 0) MenuTab = 2;
    const ImGuiStyle originalStyle = ImGui::GetStyle();
    ApplyInterfaceTheme();
    if(ss_menu_font) ImGui::PushFont(ss_menu_font);
    static int miscPage = 0;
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
            MenuChams(); ImGui::Separator(); ImGui::TextUnformatted("Player Chams colors");
            ImGui::ColorEdit3("Enemy##chams",cvar.chams_enemy); ImGui::ColorEdit3("Teammate##chams",cvar.chams_team);
            ImGui::ColorEdit3("Player glow##chams",cvar.chams_glow_rgb);
            ImGui::SliderFloat("Glow shell width",&cvar.chams_glow_width,0,24,"%.0f");
            ImGui::TextDisabled("Existing wall / viewmodel / world colors unchanged.");
            ss_native_preview::draw();
        }
        else if (MenuTab==6) {
            MenuEsp(); ImGui::Separator(); ImGui::TextUnformatted("Player ESP colors");
            ImGui::ColorEdit3("Enemy##esp",cvar.esp_enemy); ImGui::ColorEdit3("Teammate##esp",cvar.esp_team);
            ImGui::Checkbox("ESP box glow", &cvar.esp_glow_enabled);
            ImGui::ColorEdit3("Box glow color",cvar.esp_glow_rgb);
            ImGui::SliderFloat("Box glow strength",&cvar.esp_glow_strength,0,1,"%.2f");
            ImGui::TextDisabled("Player model glow is configured in Chams.");
            ss_native_preview::draw();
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
