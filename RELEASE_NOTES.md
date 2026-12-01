# Desktop Folder Widget v0.9.0

## Real Direct3D CoverFlow

v0.9.0 replaces the software-only visual path used by CoverFlow with a real Direct3D 9 renderer while preserving the original native Win32 architecture.

- Direct3D 9 is loaded dynamically only while CoverFlow is active.
- Grid does not load `d3d9.dll`.
- Cards are rendered as real 3D textured geometry with perspective projection.
- Side cards rotate in 3D around the Y axis and move through depth (Z).
- GPU linear texture filtering is enabled.
- A seven-slot texture cache keeps GPU memory bounded instead of storing every shortcut as a permanent GPU texture.
- A software renderer remains as automatic fallback if Direct3D cannot initialize.

## CoverFlow animations

Navigation now animates between applications instead of jumping instantly.

- ~240 ms cubic smoothstep transition.
- ~60 FPS timer exists only while a transition is running.
- No permanent 60 FPS render loop.
- Touch swipe, mouse wheel and XInput navigation use the same transition.
- XInput polling remains optional and limited to CoverFlow.

## Interface polish

- Bottom controls are moved substantially farther above the monitor work-area edge.
- New compact control panel with separate Left / A / Right targets.
- The A button is visually emphasized.
- The selected application name is always visible in CoverFlow, independently of Grid's ShowText setting.
- Previous and next application names are displayed discreetly at the sides.
- Folder/category name remains visible when enabled.
- Layout continues to target 16:9 handheld screens and respects the Windows taskbar.

## Resource model

The application remains native C/Win32 and CRT-free.

Direct3D is dynamically loaded through `LoadLibraryW("d3d9.dll")`; it is not a permanent import. GPU resources are released when returning to Grid, refreshing the shortcut model, destroying the widget or exiting.

Permanent imports remain the original Windows libraries:

```text
KERNEL32.dll
USER32.dll
GDI32.dll
SHELL32.dll
OLE32.dll
ADVAPI32.dll
```

## Compatibility

Existing `config.ini`, shortcut folders, custom icons, WAV sounds, Grid settings, touch controls and XInput configuration remain compatible with v0.8.0.

The software CoverFlow renderer from v0.8.0 remains available internally as fallback.

## Validation boundary

Windows x64 Release compilation, Clang static analysis, PE validation and packaging are checked by GitHub Actions. A physical Legion Go S is still required to confirm the final visual feel and controller/touch latency on the target display.
