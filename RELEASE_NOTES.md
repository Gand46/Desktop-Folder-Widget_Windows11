# Desktop Folder Widget v0.8.0

## 3D CoverFlow for handheld 16:9 screens

v0.8.0 refines the optional CoverFlow view for handheld PCs such as the Legion Go S.

- Higher-quality icon extraction at 256 px when available.
- New lightweight software 3D projection for side covers.
- Bilinear texture filtering instead of simple icon stretching.
- Center cover remains front-facing and sharp.
- Side covers are narrower, depth-scaled and trapezoid-projected.
- Layout is tuned for common 16:9 displays.
- Bottom controls use the monitor work area, keeping them above the Windows taskbar.
- Transparent desktop appearance is preserved.
- Touch swipe/tap and optional XInput Left/Right + A remain available.
- Grid remains the low-overhead default alternative.

## Resource model

The 3D renderer does not add Direct3D, Direct2D, Electron, .NET or a game engine. It reuses two temporary 32-bit DIB buffers already owned by the process and rasterizes only when CoverFlow needs repainting.

XInput remains dynamically loaded only while CoverFlow is active.

## Compatibility

Existing shortcut folders, `config.ini`, WAV sounds and v0.7.0 settings remain compatible.

Internal portable paths are preserved:

```text
Accesos\Juegos
Accesos\Emuladores
Sonidos\Abrir.wav
```

## Validation

The reference executable is built as a native Windows x64 Release binary through GitHub Actions. Runtime visual quality, touch feel and physical-controller behavior require final confirmation on the target handheld.
