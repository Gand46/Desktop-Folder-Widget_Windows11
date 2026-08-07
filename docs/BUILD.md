# Compilación de Desktop Folder Widget v0.6.0

## Requisitos

### Opción A: LLVM para Windows

- `clang.exe`.
- `lld-link.exe`.
- Ambos disponibles en `PATH`.

### Opción B: Visual Studio o Build Tools

- Herramientas de C/C++ x64.
- Ejecutar desde **x64 Native Tools Command Prompt** o permitir que el flujo de CI invoque `vcvars64.bat`.

No se usa PowerShell, CMake, NuGet ni un runtime externo.

## Compilación local

Desde la raíz:

```bat
Compilar_x64.bat
```

O directamente:

```bat
scripts\build_x64.bat
```

Forzar herramienta:

```bat
scripts\build_x64.bat --llvm
scripts\build_x64.bat --msvc
```

Para automatización sin pausa:

```bat
scripts\build_x64.bat --ci
```

El ejecutable queda en `build\DesktopFolderWidget.exe`.

## Opciones de compilación

LLVM usa, entre otras:

```text
--target=x86_64-pc-windows-msvc
-fshort-wchar
-ffreestanding
-fno-builtin
-fno-stack-protector
-funwind-tables
-Wall -Wextra -Werror
```

El enlace usa:

```text
/subsystem:windows
/entry:wWinMainCRTStartup
/nodefaultlib
/opt:ref
/opt:icf
/manifest:embed
/manifestuac:no
/machine:x64
```

`/manifestuac:no` es obligatorio porque `src/app.manifest` ya contiene el único bloque `requestedExecutionLevel`. Eliminarlo puede volver a producir un manifiesto duplicado y el error SxS de configuración en paralelo.

## Importaciones mínimas

Las bibliotecas `.lib` se generan desde `src/imports/*.def`. Esto evita depender de un SDK completo para el enlace LLVM y permite mantener explícita la superficie de importación.

## Análisis

```bat
scripts\analyze.bat
```

Usa el analizador estático de Clang cuando está disponible. El análisis no sustituye las pruebas en una sesión real de Windows 11.

## Validación del PE

```bat
scripts\verify_binary.bat
```

El script guarda informes en `build\verification` y busca dependencias no deseadas como CLR, VCRUNTIME o MSVCP.

## Paquete portable

```bat
scripts\package_release.bat
```

Crea en `dist`:

- una carpeta portable;
- el ZIP de versión;
- el EXE independiente;
- `SHA256SUMS.txt`.

El empaquetado usa `tar.exe` de Windows o `7z.exe` como respaldo; no usa PowerShell.
