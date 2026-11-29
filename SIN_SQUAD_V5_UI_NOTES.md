# SIN SQUAD V5 — layout-only update

Overlay the archive contents into the existing SIN_SQUAD_source directory. Back up the directory first. This patch replaces only source/menu.cpp, source/gui.cpp, source/gui.h and tests/menu_shell_smoke.cpp. It does not replace the loader, the local loader compiler fix, any settings files, or any game logic. No compiled binaries are supplied.

- Fixed 940 × 700 logical-pixel menu footprint, reduced to fit smaller viewports. Same size on every tab. Navigation icons and purple theme retained.
- Padded navigation and content regions, additional header spacing, and filled double-S geometry matching the launcher artwork; version text replaced with CS 1.6.
- Expanded Knifebot, KZ, Route, Route Record and Visual RGB panels. Existing functional sliders and options are retained; the change targets the unnecessary inner scrollbars. The outer content area can still scroll if the screen is small or the page is long.
- Removed the ImGui demo toggle and its rendering call.

Validation: The extracted standalone menu harness compiled with GCC in C++14 mode against bundled ImGui 1.63. It checked identical window dimensions across all eight main pages at 1280x720 and 640x480 and checked the requested panels for nested vertical scrollbars using a 15-pixel test font, inert route controls and stub keybinds. It also checked the six category selection bounds. These are headless layout checks, not Windows or game-engine rendering tests. Actual font metrics, scaling and native appearance remain to be verified.
