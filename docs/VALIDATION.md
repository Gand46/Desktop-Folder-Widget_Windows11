# Validación técnica de v0.6.0

## Compilación

- Clang 17 con destino `x86_64-pc-windows-msvc`.
- `-Wall -Wextra -Werror` sin diagnósticos.
- Análisis estático de Clang sin diagnósticos en la revisión de referencia.
- Segunda compilación con `clang-cl`, `/W4` y `/WX`.
- Enlace con LLD-Link, `/nodefaultlib`, `/manifest:embed` y `/manifestuac:no`.

## Ejecutable de referencia

```text
Formato: PE32+
Arquitectura: x86-64
Subsistema: Windows GUI
Tamaño: 111104 bytes
SHA-256: 9cc4c1e8dda161628daab2f36903eb11ead3175a93ae7d444f2701673691c4e3
```

## Mitigaciones y manifiesto

- HIGH_ENTROPY_VA.
- DYNAMIC_BASE / ASLR.
- NX_COMPAT.
- UAC `asInvoker`.
- DPI `PerMonitorV2`.
- `longPathAware=true`.
- Un único `requestedExecutionLevel`.

## Importaciones permanentes

```text
KERNEL32.dll
USER32.dll
GDI32.dll
SHELL32.dll
OLE32.dll
ADVAPI32.dll
```

No existe encabezado CLR ni dependencia de CRT externa en el ejecutable de referencia.

## Límite

La validación estructural no reemplaza la prueba en una sesión real de Windows 11. Deben verificarse visualmente el anclaje al escritorio, DWM, tacto, orientación, escalado, bandeja y consumo real en la Legion Go S.

El informe íntegro de la revisión original se conserva en [VALIDACION_TECNICA_ORIGINAL.txt](VALIDACION_TECNICA_ORIGINAL.txt).
