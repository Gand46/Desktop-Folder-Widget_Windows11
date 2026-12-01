# Change log

## v0.10.0

- Added a touch-accessible 3D options menu.
- Added hideable CoverFlow navigation controls.
- Added expanded 16:9 layout with up to four neighboring covers and titles per side.
- Added optional Direct3D cover reflections with alpha fade.
- Added optional side titles.
- Added optional deep 3D perspective.
- Added Fast / Smooth / Cinematic CoverFlow animation speeds.
- Added XInput toggle to the CoverFlow menu.
- Added current folder/category name in the upper-right corner.
- Folder header automatically avoids the touch edit button.
- Preserved Grid behavior, dynamic Direct3D loading and the software fallback.

# Change log

## v0.9.0

- Added a real dynamically loaded Direct3D 9 renderer for CoverFlow.
- Added GPU perspective projection and Y-axis rotation for cover cards.
- Added GPU linear texture filtering.
- Added ~240 ms smoothstep CoverFlow transitions with a temporary ~60 FPS timer.
- Kept the renderer idle with no permanent 60 FPS loop.
- Added a bounded seven-texture GPU cache.
- Kept the v0.8 software renderer as fallback.
- Moved navigation controls farther above the taskbar-safe edge.
- Polished the bottom control panel and emphasized the A/select action.
- Application names are always visible in CoverFlow.
- Added subtle previous/next application labels.
- Grid remains lightweight and does not load Direct3D.
- Preserved dynamic XInput loading and existing configuration compatibility.

# Change log

## v0.8.0

- Added software 3D perspective to CoverFlow side items.
- Added bilinear texture filtering for CoverFlow scaling.
- Increased CoverFlow icon extraction target to 256 px.
- Reworked CoverFlow geometry for 16:9 handheld displays.
- Repositioned bottom controls according to the monitor work area so the taskbar does not cover them.
- Preserved transparent desktop composition, touch capture and XInput navigation.
- Grid mode remains available and unchanged.
- No Direct3D/Direct2D/.NET/Electron dependency was added.

## v0.7.0

- Added optional **CoverFlow** view while keeping Grid as the default.
- CoverFlow keeps the desktop wallpaper visible and uses the existing .lnk icons as covers.
- Added touch navigation: swipe left/right, tap left/right areas, and tap the center/A control to launch.
- Added lightweight on-screen ◀ / A / ▶ controls.
- Added optional XInput navigation: D-pad or left stick left/right, A to launch.
- XInput is loaded dynamically only while CoverFlow is enabled and is polled at 50 ms.
- Controller input is ignored while another application/game owns the foreground.
- Added an almost invisible 1/255-alpha capture layer only in CoverFlow so transparent areas remain touchable.
- CoverFlow does not run the normal launch-animation timer, minimizing background work.
- Added `ViewMode` and `XInputEnabled` configuration keys.
- Preserved the adaptive touch settings window, edit mode, WAV sound, icon styling, folder sections and Grid view from v0.6.0.
- Application UI is English; legacy portable paths remain unchanged for compatibility.

## v0.6.0

- Rediseñada completamente la ventana de configuración para pantallas táctiles y resoluciones reducidas.
- La ventana se limita al área útil del monitor activo y respeta la barra de tareas.
- Añadidas cuatro páginas: Iconos, Texto y fondo, Uso y sonido y Carpetas.
- Añadida distribución adaptable para formatos anchos, estrechos, paisaje y retrato.
- Añadidos botones de navegación de 46 px y botones Guardar/Cancelar de 48 px lógicos.
- Aumentados campos, selectores y botones de acciones a aproximadamente 38–44 px lógicos.
- Añadidas fuentes de interfaz de 11 pt y lista de carpetas de 13 pt, liberadas al cerrar la configuración.
- Aumentada la altura táctil de las opciones de los desplegables.
- La ventana ahora puede redimensionarse y maximizarse.
- Añadida respuesta a cambios de DPI, resolución y orientación mediante WM_DPICHANGED y WM_DISPLAYCHANGE.
- Los errores de validación cambian automáticamente a la página que contiene el campo incorrecto.
- Ampliado el cuadro Cambiar nombre con campo de 42 px y botones de 46 px lógicos.
- Añadidas MonitorFromWindow y GetMonitorInfoW; se conservan las mismas seis DLL permanentes.
- No se añadieron hilos, servicios, temporizadores ni consumo permanente al cerrar la configuración.

## v0.5.0

- Añadido botón táctil de edición visible en el propio widget.
- Botón visible de 40 px lógicos dentro de una zona reservada de 48 px lógicos con símbolo azul de lápiz y marca verde para salir.
- Añadido gesto opcional de mantener pulsado un icono durante 700 ms.
- El temporizador del gesto solo se crea durante la pulsación y se cancela por movimiento o liberación.
- Añadido icono opcional en la bandeja del sistema: toque/clic izquierdo alterna edición y toque secundario/clic derecho abre el menú.
- Restauración automática del icono de bandeja después de reiniciarse Explorer.
- Añadido argumento `--edit` para alternar el modo de una instancia en ejecución o iniciar directamente en edición.
- Incluido `Alternar_Modo_Edicion.bat` para accesos directos o asignaciones externas.
- Ampliada la zona táctil de redimensionamiento en modo edición de 32 a 52 px lógicos.
- Aumentada la tolerancia al movimiento del dedo antes de cancelar una pulsación.
- Añadidas opciones independientes `ShowEditButton`, `LongPressEdit` y `ShowTrayIcon`.
- No se añadió sondeo de XInput ni temporizador permanente de mando.
- Conservadas todas las funciones gráficas y de sonido de v0.4.0.

## v0.4.0

- Añadido modo edición temporal para el tema completamente transparente.
- Añadido atajo global `Ctrl + Shift + F12`.
- Añadido sonido WAV opcional mediante `PlaySoundW` cargado dinámicamente.
- Añadidos selector de archivo, ruta editable, botón de prueba y sonido de ejemplo.
- Conservada la corrección SxS y `/manifestuac:no`.

## v0.3.0

- Selector nativo de fuente y tamaño de 6 a 72 puntos.
- Formas de icono: original, cuadrado redondeado, círculo, hexágono y rombo.
- Modos de color: original, escala de grises, blanco y negro.
- Sombra ligera opcional.
- Selector de color de fondo, opacidad y margen transparente.

## v0.2.1

- Corrección del error SxS “la configuración en paralelo no es correcta”.
- Prevención de un segundo manifiesto UAC generado por el enlazador.

## v0.2

- Tema transparente.
- Opción para ocultar nombres de carpetas.
- Animaciones Pulso, Rebote, Balanceo y Presión.
- Modo Sin animación.

## v0.1

- Primera versión nativa Win32 x64.
- Lectura de varias carpetas de accesos `.lnk`.
- Cuadrícula, iconos personalizados, texto opcional y vigilancia por eventos.
