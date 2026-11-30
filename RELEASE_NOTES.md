# Desktop Folder Widget v0.7.0

## Optional transparent CoverFlow

v0.7.0 adds a second, optional launcher view inspired by classic Cover Flow. **Grid remains the default**, so existing users do not have to change their layout.

CoverFlow reuses the icons already stored in each `.lnk`: the selected application is shown large in the center, with smaller neighboring applications on both sides. The widget remains visually transparent so the Windows wallpaper stays visible behind it.

## Touch controls

- Swipe left/right anywhere in CoverFlow to change selection.
- Tap the left or right area to move.
- Tap the center or the on-screen **A** control to launch.
- The bottom **◀ / A / ▶** controls provide a clear touch target.
- Long-press/edit mode from previous versions remains available.

Because Windows color-key transparency normally lets touches pass through completely transparent pixels, CoverFlow creates a temporary capture layer at only 1/255 opacity. It exists only while CoverFlow is active and is destroyed when returning to Grid or entering edit mode.

## XInput

XInput support is optional.

- D-pad Left/Right: previous/next.
- Left analog stick: previous/next.
- A: launch selected application.
- Polling interval: 50 ms (~20 Hz).
- XInput DLL is loaded dynamically only while CoverFlow is enabled.
- Input is ignored while another application or game is in the foreground.

The executable does not gain a permanent XInput import.

## Compatibility

Existing `config.ini`, shortcut folders and WAV files remain compatible. New settings:

```ini
ViewMode=0
XInputEnabled=1
```

`ViewMode=0` is Grid and `ViewMode=1` is CoverFlow. Grid remains available at all times as the low-overhead default view.

Internal portable paths such as `Accesos\Juegos`, `Accesos\Emuladores` and `Sonidos\Abrir.wav` are preserved to avoid breaking existing installations.

## Validation scope

The project is built and verified as a native Windows 11 x64 PE executable through GitHub Actions. Runtime touch behavior and physical XInput behavior still require final verification on the target handheld.
