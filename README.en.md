# Desktop Folder Widget v0.6.0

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

## Touch-first configuration in v0.6.0

The settings window is split into four pages and constrained to the active monitor work area. It respects the taskbar, adapts to DPI and orientation, provides compact and wide layouts, and uses larger touch targets.

Edit mode can be toggled without a keyboard through the on-screen button, long press, tray icon, or:

```text
DesktopFolderWidget.exe --edit
```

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
