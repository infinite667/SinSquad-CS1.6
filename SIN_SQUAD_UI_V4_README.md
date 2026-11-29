# SIN SQUAD V4 — presentation-only cumulative patch

Based on Development V2 and V3. Contains the prior V3 presentation files plus refinements to the native menu shell, dark Win32 launcher client area and console text. No new gameplay logic, no keybind behavior changes, no injector behavior changes.

The menu retains the original bundled ImGui 1.63 renderer. Navigation is vector-drawn without the old image icons. Compact pages have smaller dimensions; movement/keybind panels have additional vertical room. Legacy mouse backdrop is not drawn. Font uses Segoe UI when available.

The launcher uses a dark client-area brush, an owner-drawn purple GitHub button, and the V3 logo assets. The operating-system-controlled caption bar may remain light. Native Windows rendering and resource compilation have not been tested.

Startup console text uses SIN SQUAD and https://github.com/infinite667, with original dynamic menu key messages retained. No original copyright notices removed. Original acknowledgments include BloodSharp and oxiKKK in the original console; launcher source credited Liu Zewei and Fluttershy in the inherited project. The original MIT license is included; infinite667 is credited for modified interface branding only.

The standalone smoke test uses mock panels. It does not validate real in-game rendering or Windows launcher behavior. No compiled DLL or executable is included.

Final console refinement: removed the on-screen original-contributor notice and UI version suffix; retained the original license and documentation attribution. This complete source archive merges Development V2 and the cumulative V4 presentation patch. No Windows build or runtime test was performed for this merge.
