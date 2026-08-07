# Desktop Folder Widget v0.6.0

## Cambio principal

La ventana de configuración fue rediseñada para ajustarse a pantallas pequeñas, escalado alto y uso táctil. Ya no se desborda fuera del monitor: se limita al área útil, respeta la barra de tareas y recalcula su distribución al cambiar DPI, resolución, orientación o tamaño.

## Incluye

- Cuatro páginas de configuración: Iconos, Texto y fondo, Uso y sonido y Carpetas.
- Distribuciones ancha y compacta.
- Botones y campos de mayor altura para pantalla táctil.
- Configuración redimensionable y maximizable.
- Botones Guardar y Cancelar permanentemente visibles.
- Modo edición táctil mediante botón, pulsación prolongada, bandeja o `--edit`.
- Fondo transparente o de color, formas de icono, blanco y negro, sombra, tipografía y animaciones opcionales.
- Sonido WAV opcional y carga dinámica de la biblioteca multimedia.
- Compatibilidad con configuraciones creadas desde v0.1 hasta v0.5.0.

## Actualización

Cierra la versión anterior y sustituye `DesktopFolderWidget.exe`. Conserva `config.ini`, `Accesos` y `Sonidos` para mantener toda la configuración.

## Validación del ejecutable de referencia

```text
SHA-256: 9cc4c1e8dda161628daab2f36903eb11ead3175a93ae7d444f2701673691c4e3
Tamaño: 111104 bytes
Formato: PE32+ x86-64, Windows GUI
UAC: asInvoker
DPI: PerMonitorV2
```

El ejecutable no está firmado digitalmente. La prueba gráfica y táctil definitiva debe realizarse en Windows 11.
