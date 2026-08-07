# Arquitectura

## Objetivo

Desktop Folder Widget prioriza una superficie pequeña, comportamiento predecible en reposo y compatibilidad con el escritorio clásico de Windows 11.

## Componentes de ventana

El programa registra varias clases Win32:

- **Controller**: ventana oculta que coordina mensajes, recarga, reconexión con Explorer, instancia única y bandeja.
- **Widget**: superficie principal con iconos, texto, desplazamiento y entrada.
- **Background**: ventana en capas usada solo cuando existe un fondo con opacidad.
- **EditOverlay**: capa temporal que captura toda la superficie transparente durante el modo edición.
- **Settings**: ventana modal adaptable con cuatro páginas.
- **Rename**: cuadro modal táctil para renombrar una sección.

El widget localiza el host del escritorio mediante `Progman` y `SHELLDLL_DefView` y se adjunta como ventana hija. Si Explorer se reinicia, un temporizador limitado intenta volver a adjuntarlo y restaura el icono de bandeja.

## Instancia única y comando externo

Un mutex local evita dos instancias permanentes. Una segunda ejecución con `--edit` encuentra el controlador existente, publica un mensaje de aplicación y termina. No queda un proceso auxiliar residente.

## Lectura de accesos directos

Los `.lnk` se procesan mediante COM con `IShellLinkW` e `IPersistFile`. La aplicación consulta la ubicación de icono guardada en el acceso y usa el destino o Shell como respaldo.

Solo se enumeran archivos `.lnk` directamente dentro de cada carpeta configurada; no se recorren subcarpetas.

## Vigilancia de carpetas

Existe un hilo de vigilancia con una reserva de pila reducida. El hilo crea notificaciones de cambio para las carpetas válidas y queda bloqueado en `WaitForMultipleObjects`. No recorre directorios periódicamente ni mantiene un ciclo activo de CPU.

Los eventos se consolidan mediante un temporizador corto antes de reconstruir la lista e iconos.

## Renderizado

El widget usa GDI y doble búfer en la región invalidada. En el perfil original, los iconos se dibujan directamente. Las formas, modos monocromos y sombras reutilizan dos búferes DIB globales, evitando una copia por acceso.

El fondo translúcido se mantiene en una ventana separada para que la opacidad no afecte iconos ni texto. En tema transparente o con opacidad cero esa ventana se destruye.

## Temporizadores

No existe un temporizador de animación permanente. Los temporizadores se crean únicamente para:

- ocho cuadros de una animación de apertura;
- una pulsación prolongada en curso;
- consolidar cambios de carpeta;
- reconectar temporalmente con Explorer.

## DLL dinámicas

- `comdlg32.dll`: selector de fuente, color o WAV; se libera al cerrar el cuadro.
- `winmm.dll`: `PlaySoundW`; se carga después de la primera reproducción y se libera al desactivar el sonido o salir.

Las importaciones permanentes quedan limitadas a KERNEL32, USER32, GDI32, SHELL32, OLE32 y ADVAPI32.

## Configuración

`config.ini` está junto al ejecutable y se escribe en UTF-16 mediante las funciones de perfil de Windows. Las rutas relativas se resuelven desde la carpeta del programa.
