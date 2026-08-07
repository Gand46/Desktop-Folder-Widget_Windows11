# Configuración portable

`config.ini` se guarda junto al ejecutable en UTF-16. Se recomienda cambiar valores desde la interfaz; la edición manual es útil para diagnóstico o despliegues repetibles.

## Sección `[General]`

| Clave | Rango o valores | Descripción |
|---|---|---|
| `IconSize` | 16–256 | Tamaño del icono en píxeles lógicos. |
| `Columns` | 0–20 | `0` calcula columnas automáticamente. |
| `Gap` | 0–64 | Separación entre celdas. |
| `ShowText` | 0/1 | Muestra nombres de aplicaciones. |
| `ShowFolderNames` | 0/1 | Muestra títulos de secciones. |
| `Theme` | 0/1 | `0` color personalizado, `1` transparente. |
| `Animation` | 0–4 | Ninguna, pulso, rebote, balanceo o presión. |
| `SoundEnabled` | 0/1 | Reproduce WAV después de abrir un acceso. |
| `SoundFile` | ruta | Ruta absoluta o relativa al programa. |
| `ShowEditButton` | 0/1 | Botón táctil azul/verde. |
| `LongPressEdit` | 0/1 | Pulsación prolongada de aproximadamente 700 ms. |
| `ShowTrayIcon` | 0/1 | Icono de bandeja. |
| `FontName` | texto | Familia instalada en Windows. |
| `FontSize` | 6–72 | Tamaño en puntos. |
| `FontWeight` | 100–900 | Peso GDI; 400 normal, 700 negrita. |
| `FontItalic` | 0/1 | Cursiva. |
| `IconShape` | 0–4 | Original, redondeado, círculo, hexágono, rombo. |
| `IconColorMode` | 0–3 | Color, gris, blanco, negro. |
| `IconShadow` | 0/1 | Sombra ligera. |
| `BackgroundColor` | `COLORREF` | Valor numérico nativo de Windows. |
| `BackgroundOpacity` | 0–100 | Opacidad del fondo, no de iconos o texto. |
| `BackgroundMargin` | 0–64 | Margen transparente desde los bordes. |
| `Locked` | 0/1 | Bloquea posición y tamaño en modo normal. |
| `StartWithWindows` | 0/1 | Inicio automático del usuario actual. |
| `X`, `Y` | entero | Posición dentro del host del escritorio. |
| `Width`, `Height` | 260–4000 / 160–4000 | Tamaño guardado del widget. |
| `FolderCount` | 0–32 | Número de secciones configuradas. |

## Secciones de carpetas

Cada sección usa:

```ini
[Folder1]
Name=Juegos
Path=Accesos\Juegos
```

Las rutas pueden ser relativas o absolutas. Solo se leen `.lnk` directamente dentro de la carpeta.

## Ejemplo austero

```ini
Theme=1
ShowText=0
ShowFolderNames=0
IconShape=0
IconColorMode=0
IconShadow=0
Animation=0
SoundEnabled=0
ShowTrayIcon=0
```

## Compatibilidad

La v0.6.0 completa claves ausentes con valores seguros y puede abrir configuraciones de v0.1 a v0.5.0.
