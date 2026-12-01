# Desktop Folder Widget v0.10.0

**Desktop Folder Widget** is a native Windows 11 desktop launcher. It stays attached to the desktop, reads `.lnk` shortcuts from one or more folders, and renders every folder as a separate section.

It is designed for low resource usage and touch-first handheld PCs such as the **Lenovo Legion Go S**.

- Platform: Windows 11 x64.
- Implementation: native C with Win32/GDI.
- License: MIT.
- No Rainmeter, .NET, Electron, WebView, XAML, PowerShell, services, telemetry, or network access.

## Highlights

- Up to 32 shortcut folders.
- 16–256 px icons and automatic or fixed grids.
- Optional item labels and folder headings.
- Uses the icon stored in each shortcut without drawing the shortcut arrow.
- Original, rounded, circular, hexagonal, and diamond icon masks.
- Color, grayscale, white monochrome, or black monochrome rendering.
- Optional shadows, short launch animations, and WAV launch sound.
- Transparent or colored background with configurable opacity and margin.
- Font family, weight, italic style, and size selection.
- Event-driven folder monitoring instead of periodic directory scans.

## Touch-first configuration in v0.10.0

The settings window is split into four pages and constrained to the active monitor work area. It respects the taskbar, adapts to DPI and orientation, provides compact and wide layouts, and uses larger touch targets.

Edit mode can be toggled without a keyboard through the on-screen button, long press, tray icon, or:

```text
DesktopFolderWidget.exe --edit
```

## Direct3D CoverFlow view

CoverFlow now includes a compact **3D ⋮** menu in the upper-left corner. It can hide navigation controls, enable an expanded 16:9 layout, toggle GPU reflections and side titles, deepen perspective, toggle XInput and select Fast/Smooth/Cinematic animation speeds. The current folder name is shown in the upper-right corner.

v0.10.0 adds an optional transparent CoverFlow-style view while keeping Grid as the default.

The v0.10.0 renderer dynamically loads Direct3D 9 only while CoverFlow is active. Covers are real 3D textured geometry with perspective projection, Y-axis rotation and GPU linear filtering. Navigation uses a ~240 ms smoothstep transition with a temporary ~60 FPS timer; there is no permanent animation loop. Application names are always visible in CoverFlow, with subtle previous/next labels, and the controls sit higher inside the taskbar-safe work area.

- Swipe or tap left/right to change selection.
- Tap the center or **A** control to launch.
- Optional XInput: D-pad/left stick Left/Right + **A**.
- XInput is loaded dynamically and polled only while CoverFlow is active.
- Controller input is ignored while another application/game is in the foreground.
- A 1/255-alpha capture layer exists only in CoverFlow so transparent areas remain touchable without visually hiding the wallpaper.
- Existing `.lnk` icons are reused; no cover database or heavy graphics engine is added.

`ViewMode=0` selects Grid and `ViewMode=1` selects CoverFlow. `XInputEnabled=1` enables controller support when CoverFlow is active.

## Build

Run from Windows without PowerShell:

```bat
Compilar_x64.bat
```

Supported toolchains:

- LLVM for Windows with `clang.exe` and `lld-link.exe` in `PATH`.
- Visual Studio or Build Tools from an x64 Native Tools command prompt.

See [docs/BUILD.md](docs/BUILD.md). The repository also includes GitHub Actions workflows for CI builds and tagged releases.

## Validation boundary

The code, compiler warnings, static analysis, manifest, imports, and PE structure were checked. A real Windows 11 session and Legion Go S were not available in the build environment, so final touch behavior and real resource usage must be measured on the target device.

Spanish documentation: [README.md](README.md).

## License

MIT. See [LICENSE](LICENSE).
