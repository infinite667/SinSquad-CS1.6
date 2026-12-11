# SIN SQUAD | Counter-Strike 1.6

> A C++ Counter-Strike 1.6 project focused on interface modernization and isolated offline testing.

![Version](https://img.shields.io/badge/version-V5-8b5cf6)
![Language](https://img.shields.io/badge/language-C%2B%2B-8b5cf6)
![Platform](https://img.shields.io/badge/platform-Windows%20x86-222222)
![License](https://img.shields.io/badge/license-MIT-222222)

**SIN SQUAD** is written in C++ for the GoldSrc engine. This fork focuses on modernizing the native user interface, visual customization, local model previews and project branding while retaining the inherited gameplay code.

> Development snapshot for authorized, isolated research and offline testing. This project is not intended for use in public matches or on servers where modifications are prohibited.

## Overview

- Dark purple and charcoal interface with a custom double-S logo.
- Consistent menu dimensions, responsive settings panels and modern vector navigation icons.
- Improved typography, spacing and category organization.
- Independent enemy and teammate visual color settings, with adjustable glow appearance.
- Native preview of locally installed GoldSrc player models and textures.
- Branded Windows launcher and startup console.
- Standalone tests for interface layout and model rendering.

## Menu organization

| Category | Description |
| --- | --- |
| Legit | Inherited weapon-specific aim and trigger settings. |
| Rage | Inherited combat and orientation settings. |
| Knifebot | Inherited knife-related settings. |
| Visuals / ESP | Overlay appearance, colors and model preview. |
| Chams | Model appearance, materials and glow settings. |
| KZ | Inherited movement settings. |
| Route | Inherited route recording and management. |
| Misc | Interface customization, shared visual colors and utilities. |

## V1 changes

- Fixed menu size across all main categories, with viewport-aware scaling.
- Matching filled double-S branding in the native menu and launcher.
- Refined header padding and navigation spacing.
- Expanded Knifebot, KZ, Route, Route Record and Visual RGB panels to reduce nested scrolling.
- Removed the ImGui demo toggle.
- Retained the existing gameplay algorithms and functional settings sliders.

## Technical information

| Component | Details |
| --- | --- |
| Game engine | GoldSrc |
| Language | C++ |
| Interface | Dear ImGui 1.63 |
| Graphics | OpenGL |
| Platform | Windows, 32-bit (x86) |
| Project format | Visual Studio solution and C++ projects |
| Settings | `cvar.ini` |

## Project structure

| Path | Contents |
| --- | --- |
| `source/` | Native interface, rendering and inherited game integration |
| `imgui/` | Bundled Dear ImGui library |
| `loader/` | Inherited Windows loader and branding resources |
| `tests/` | Standalone menu and model preview smoke tests |
| `design/` | Interface design reference |
| `LICENSE` | Original MIT license and copyright notice |

## Development and limitations

V1 is a stable release. The standalone layout, synthetic model parsing and mock rendering tests establish the safety or compatibility of the full project. The native preview uses a static model pose and approximates game-engine effects

## Responsible use

Use only in an environment where you have explicit authorization to inspect and modify the software. Respect applicable game licenses, server rules and platform terms. Unauthorized gameplay modifications can result in account or server penalties. No claims of anti-cheat bypass, undetectability or guaranteed compatibility are made.

## Credits and license

**Fork interface, presentation and branding:** [infinite667](https://github.com/infinite667)

The inherited project is distributed under the [MIT License](LICENSE). Preserve the original copyright and permission notices when redistributing the software. Third-party components remain subject to their respective licenses.

This independent project is not affiliated with Valve, Counter-Strike, or the music group of the same name.
