# SIN SQUAD — development V2: visual controls and native asset preview

Based on the supplied V1 native UI source ZIP. Original license, upstream attribution, gameplay algorithms and existing game integration are retained. No new compiled DLL is supplied.

## Implemented source changes

- Player ESP: independent enemy/teammate RGB colors, optional box-border glow with its own RGB and strength, existing opacity control. Existing target highlighting is retained; when active it can override the ordinary team color. Existing overlay geometry and eligibility logic are unchanged.
- Player Chams: independent enemy/teammate visible-model RGB colors, separate glow RGB and shell width. Existing hidden-model, world-model and viewmodel colors remain unchanged. The original material mode settings are retained; no additional wall-rendering behavior was added.
- Native preview on both Visuals / ESP and Chams: reads local GoldSrc IDST v10 player mesh files and indexed palettes directly from the installation's `models/player` folders, including a companion `T.mdl` texture file when present. Team selection follows the existing local-team state; when not joined, a manual fallback is available. Eight stock model variants are selectable. A cached software rasterizer draws the selected mesh with a static bind pose, rotation, basic material/tint/flat variants, glow, skeleton and hitbox outlines. The same current settings drive the model and overlay preview, including the independent box-glow helper. Sample labels and sample health are not real player data. No engine entity is submitted or mutated by the preview.
- New appearance settings use the existing `cvar.ini` registry. The config reader now passes the true buffer capacity and preserves initialized defaults for missing/empty keys, so pre-V2 configs do not clear the new defaults. This also changes missing-key behavior for older settings.
- The original V1 smoke test is retained. Added model-parser/raster tests and a headless ImGui native preview integration test with a mocked OpenGL API.

## Model files and limitations

The ZIP contains no original Valve player `.mdl` assets; the preview attempts to read them from `pfnGetGameDirectory()/models/player/<name>/<name>.mdl`, falling back to the relative `cstrike` directory when that API is unavailable. Reload the model if the file path becomes available. Only the first submodel of each body part and the first skin family are rendered. Sequence animation, in-engine lighting/material semantics, transparency, custom server-selected skin detection, and all special ESP indicators are not reproduced. The preview's glow is a software approximation of the existing game glow shell, and the box and sample labels are approximate. Chams opacity is not newly implemented. Original `.mdl` assets and real OpenGL contexts have not been exercised here, so exact visual parity and path resolution require Windows testing. The color settings are linked to existing renderer code but that renderer has not been built or executed.

## Tests

Run from this directory on Linux, using the bundled ImGui:

```sh
g++ -std=c++11 -Wall -Wextra -Isource tests/model_preview_smoke.cpp -o /tmp/ss_model_test && /tmp/ss_model_test
g++ -std=c++11 -Iimgui -Isource tests/native_visual_preview_smoke.cpp imgui/imgui.cpp imgui/imgui_draw.cpp -o /tmp/ss_native_test && /tmp/ss_native_test
g++ -std=c++11 -Iimgui -Isource tests/menu_shell_smoke.cpp imgui/imgui.cpp imgui/imgui_draw.cpp -o /tmp/ss_menu_test && /tmp/ss_menu_test
```

These tests do not compile the Windows DLL, exercise the actual game hooks, or establish that the supplied third-party code is safe. The native UI smoke test uses synthetic geometry and mocked GL functions. Full MSVC v142/Win32 compilation, original assets, actual OpenGL upload, config migration and save/load, and stability verification remain pending. The old V1 design HTML and V1 port notes are included for historical reference. The modern player-management interface, named config profiles and persistence of the interface accent remain pending. Use an authorized isolated/offline environment for testing.
