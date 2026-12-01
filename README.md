# Desktop Folder Widget v0.10.0

**Desktop Folder Widget** es un lanzador de escritorio nativo para Windows 11. Se integra como un widget permanente, lee accesos directos `.lnk` desde una o varias carpetas y presenta cada carpeta como una sección independiente.

Está pensado para equipos donde importan el consumo reducido, la interfaz táctil y la ausencia de dependencias pesadas, incluida la **Lenovo Legion Go S**.

- Plataforma: Windows 11 x64.
- Implementación: C nativo + Win32/GDI.
- Licencia: MIT.
- Sin Rainmeter, .NET, Electron, WebView, XAML, PowerShell, servicios ni conexión de red.
- Ejecutable portable y configuración local en `config.ini`.

## Inicio rápido

1. Descarga el ZIP portable desde **Releases**.
2. Extrae todo en una carpeta permanente, por ejemplo `C:\Tools\DesktopFolderWidget`.
3. Copia accesos `.lnk` dentro de `Accesos\Juegos`, `Accesos\Emuladores` o las carpetas que agregues.
4. Ejecuta `DesktopFolderWidget.exe`.
5. Toca el botón azul de edición para mover o redimensionar el widget.

## Funciones principales

- Hasta 32 carpetas independientes.
- Iconos entre 16 y 256 px.
- Columnas automáticas o cuadrícula fija de 1 a 20 columnas.
- Texto de aplicaciones y nombres de carpetas activables por separado.
- Respeto del icono personalizado guardado en cada `.lnk`, sin dibujar la flecha de acceso directo.
- Formas: original, cuadrado redondeado, círculo, hexágono y rombo.
- Color original, escala de grises, monocromo blanco o monocromo negro.
- Sombra opcional para los iconos.
- Fuente, estilo y tamaño entre 6 y 72 puntos.
- Fondo transparente o color personalizado con opacidad y margen configurables.
- Animaciones breves opcionales: pulso, rebote, balanceo y presión; también existe modo sin animación.
- Sonido WAV opcional al abrir una aplicación.
- Vigilancia de cambios en carpetas mediante eventos de Windows, sin escaneo periódico.

## CoverFlow Direct3D de v0.10.0

CoverFlow incorpora ahora un menú táctil **3D ⋮** en la esquina superior izquierda. Permite ocultar los controles, activar el diseño expandido 16:9, habilitar reflejos GPU, mostrar u ocultar títulos laterales, aumentar la profundidad 3D, activar/desactivar XInput y elegir animación rápida, suave o cinematográfica. El nombre de la carpeta actual aparece en la esquina superior derecha.

Además de la cuadrícula tradicional, v0.10.0 incorpora una vista **CoverFlow** opcional:

En v0.10.0 CoverFlow usa Direct3D 9 real, cargado dinámicamente solo al entrar en esta vista. Las carátulas son geometría 3D texturizada con perspectiva, rotación sobre el eje Y y filtrado lineal de GPU. La navegación incorpora una transición suave de unos 240 ms sin mantener un bucle de 60 FPS cuando está en reposo. Los iconos se solicitan a 256 px cuando el recurso lo permite, los laterales se proyectan como trapecios y el elemento central conserva una presentación frontal nítida. El diseño está optimizado para pantallas 16:9 y los controles inferiores respetan el área útil del monitor para permanecer por encima de la barra de tareas.

- mantiene visible el fondo de pantalla mediante transparencia;
- reutiliza los iconos de los accesos `.lnk`, sin una base de datos de carátulas;
- muestra el elemento seleccionado grande al centro y vecinos más pequeños a ambos lados;
- permite deslizar a izquierda/derecha o tocar las zonas **◀ / A / ▶**;
- admite mando XInput: D-pad o stick izquierdo para navegar y **A** para abrir;
- carga XInput dinámicamente solo cuando CoverFlow está activo;
- ignora el mando cuando otra aplicación o juego tiene el foco;
- usa una capa táctil de 1/255 de opacidad únicamente en CoverFlow para capturar toques sobre píxeles transparentes.

El nombre de la aplicación seleccionada siempre se muestra en CoverFlow y los elementos anterior/siguiente incluyen etiquetas discretas. Los controles inferiores se sitúan más arriba dentro del área segura del monitor.\n\nLa cuadrícula sigue siendo el modo predeterminado. En `config.ini`, `ViewMode=0` es Grid y `ViewMode=1` es CoverFlow.

## Interfaz táctil de v0.10.0

La configuración se divide en cuatro páginas: **Iconos**, **Texto y fondo**, **Uso y sonido** y **Carpetas**. La ventana:

- se limita al área útil del monitor activo;
- respeta la barra de tareas;
- se adapta a DPI, resolución, orientación y tamaño disponible;
- cambia entre distribución ancha y compacta;
- mantiene visibles los botones Guardar y Cancelar;
- utiliza controles más altos y cómodos para pantalla táctil.

Para editar sin teclado se puede usar el botón táctil, una pulsación prolongada sobre un icono, el icono de bandeja o el comando:

```text
DesktopFolderWidget.exe --edit
```

El atajo `Ctrl + Shift + F12` se conserva como alternativa.

## Diseño de bajo consumo

El programa no mantiene un motor de widgets ni un navegador embebido. La ventana de configuración solo existe mientras está abierta. Las animaciones y la pulsación prolongada crean temporizadores únicamente durante su uso. La vigilancia de carpetas usa un hilo bloqueado en eventos del sistema, no un ciclo de sondeo.

Las seis DLL importadas permanentemente siguen siendo:

```text
KERNEL32.dll
USER32.dll
GDI32.dll
SHELL32.dll
OLE32.dll
ADVAPI32.dll
```

`winmm.dll` se carga dinámicamente solo al reproducir un WAV, `comdlg32.dll` solo mientras se usa un selector nativo y XInput se carga dinámicamente únicamente mientras CoverFlow está activo.

## Compilar

No se usa PowerShell. En Windows:

```bat
Compilar_x64.bat
```

El script admite:

- LLVM para Windows con `clang.exe` y `lld-link.exe` en `PATH`.
- Visual Studio o Build Tools desde **x64 Native Tools Command Prompt**.

El resultado queda en:

```text
build\DesktopFolderWidget.exe
```

Para análisis, empaquetado y validación:

```bat
scripts\analyze.bat
scripts\verify_binary.bat
scripts\package_release.bat
```

Consulta [docs/BUILD.md](docs/BUILD.md) para todos los detalles.

## Estructura del repositorio

```text
src/             Código C, encabezado Win32 mínimo, manifiesto e importaciones
assets/          Recursos distribuidos, actualmente el WAV de ejemplo
packaging/       Plantilla del paquete portable
scripts/         Compilación, análisis, validación y empaquetado
examples/        Ejemplo de carpetas de accesos directos
docs/            Arquitectura, configuración, controles y solución de problemas
.github/         Flujos de CI, publicación e informes de incidencias
```

## Documentación

- [Compilación](docs/BUILD.md)
- [Arquitectura](docs/ARCHITECTURE.md)
- [Configuración](docs/CONFIGURATION.md)
- [Control táctil y modo edición](docs/TOUCH_AND_EDIT_MODE.md)
- [Solución de problemas](docs/TROUBLESHOOTING.md)
- [Validación técnica](docs/VALIDATION.md)
- [Privacidad](docs/PRIVACY.md)
- [Publicación en GitHub](docs/PUBLISHING.md)

## Alcance de validación

La v0.10.0 se compila y analiza como PE32+ x86-64, sin CLR ni CRT externa, con UAC `asInvoker`, DPI `PerMonitorV2`, `longPathAware`, ASLR y NX. El entorno de construcción no dispone de una sesión gráfica real de Windows 11 ni de una Legion Go S física; la interacción táctil y el consumo real deben comprobarse en el equipo de destino.

## Contribuir

Antes de enviar cambios, consulta [CONTRIBUTING.md](CONTRIBUTING.md). El proyecto conserva como requisitos centrales el diseño Win32 nativo, la ausencia de sondeo permanente y el uso de scripts oficiales sin PowerShell.

## Licencia

MIT. Consulta [LICENSE](LICENSE).

English documentation: [README.en.md](README.en.md).
