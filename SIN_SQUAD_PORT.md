# SIN SQUAD — native UI port (development snapshot)

This snapshot is a presentation-layer port of the approved V6 browser design to the supplied eV0L project. Original MIT license and attribution are retained. It is not a completed or validated game DLL.

## Changes in `source/menu.cpp`

- New dark purple ImGui window and sidebar; original page functions remain in place.
- Original double-S-inspired wordmark drawn in ImGui; existing bundled navigation textures are reused, rather than new vector navigation artwork.
- Navigation order: Legit, Rage, Knifebot, Visuals / ESP, Chams, KZ, Route, Misc.
- Compact category/weapon selectors; changing category resets the selected weapon, and invalid category/weapon values are normalized.
- Misc contains interface color presets and an independent custom accent, existing shared visual RGB, and shortcuts to the original tools. Interface colors are session-only.
- Existing mode controls and settings save remain accessible. Legacy animated menu background and button spin are not exposed in the modern shell.
- Replaced the original three-float buffer passed to a four-channel color picker with the three-channel picker.
- No changes to combat logic, game hooks, rendering implementation or player targeting algorithms.

## Not yet implemented in native UI

- Live original player model preview and rendering parity with the engine; `design/Sin_Squad_V6_Model_Preview.html` is a separate reference prototype with manually imported models.
- Independent per-team ESP/Chams colors, independent glow color/intensity, and the modern player list / per-player modes. Existing visual settings use shared RGB; original ID Hook remains accessible.
- Named configuration profiles; original single `cvar.ini` save remains.
- Persisting the interface accent, full layout parity, modern vector icon replacement, actual Windows compilation or game testing.

## Validation

A standalone headless smoke test built and ran with GCC and bundled ImGui 1.63. It exercises an extracted copy of the new UI shell with stub page functions, renders ImGui draw data for page IDs 1–9, and checks invalid weapon selections across all six categories and invalid negative indices. This is not a test of the full Windows project, real UI interactions, the game engine or original DLL functionality.

To reproduce the isolated test from the project directory on Linux:

```sh
g++ -std=c++11 -Iimgui -Isource tests/menu_shell_smoke.cpp imgui/imgui.cpp imgui/imgui_draw.cpp -o /tmp/sin_menu_test
/tmp/sin_menu_test
```

The original Visual Studio solution uses the Windows SDK and v142 toolset. The full solution has not been compiled here. The original archive includes third-party library files and embedded resources; these are retained as supplied, not independently security-audited. No newly built DLL is included. Review the original code and use only an authorized isolated environment for any eventual tests.
