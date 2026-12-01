# Desktop Folder Widget v0.10.0

## CoverFlow 3D options menu

v0.10.0 adds a touch-friendly **3D ⋮** menu in the upper-left corner of CoverFlow. Changes apply immediately and are stored in `config.ini`.

Available options:

- Show / hide navigation controls.
- Expanded 16:9 layout.
- Cover reflections.
- Side application titles.
- Deep 3D perspective.
- XInput navigation.
- Animation speed: Fast, Smooth or Cinematic.
- Reset 3D options.

## Expanded 16:9 mode

Expanded mode is designed for handheld 16:9 screens.

- Up to four neighboring covers can be shown on each side.
- Up to four application titles are shown on each side when side titles are enabled.
- Spacing and depth are compressed to use horizontal screen space more effectively.
- The selected title remains centered and always visible.

## Current folder header

The folder/category containing the selected shortcut is always shown in the upper-right corner while using CoverFlow.

If the touch edit button is enabled, the folder title automatically reserves enough space so the two controls do not overlap.

## Optional reflections

Cover reflections are rendered by Direct3D using the same GPU texture already loaded for the cover.

- The reflection is vertically mirrored.
- Alpha fades from the cover edge toward transparency.
- No second permanent texture is allocated.
- The option can be toggled instantly from the 3D menu.

## Resource behavior

Grid remains unchanged and does not load Direct3D.

CoverFlow still loads `d3d9.dll` dynamically. The expanded layout uses a bounded nine-texture cache. Reflection reuses those textures and the animation timer exists only while a transition is active.

The software renderer remains available as fallback if Direct3D initialization fails.

## Compatibility

Existing folders, shortcuts, custom icons, WAV sounds, Grid settings, touch controls and XInput configuration remain compatible.

New optional configuration keys:

```ini
CoverFlowShowControls=1
CoverFlowExpanded=0
CoverFlowReflection=1
CoverFlowSideLabels=1
CoverFlowDeep=0
CoverFlowAnimationSpeed=1
```

Animation speed values: 0 = Fast, 1 = Smooth, 2 = Cinematic.

## Validation boundary

Windows x64 Release compilation, Clang static analysis, PE validation and packaging are checked by GitHub Actions. Final visual tuning and physical touch/controller feel must still be confirmed on the Legion Go S.
