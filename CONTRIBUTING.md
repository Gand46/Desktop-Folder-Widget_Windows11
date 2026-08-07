# Contribuir a Desktop Folder Widget

Gracias por ayudar a mejorar el proyecto. Antes de abrir un pull request, crea o enlaza una incidencia que describa el problema, el caso de uso y el impacto esperado.

## Requisitos de diseño

Los cambios deben preservar, salvo discusión explícita:

- C nativo y Win32 x64.
- Ausencia de .NET, Electron, WebView, XAML Islands y motores de widgets.
- Ausencia de scripts oficiales en PowerShell.
- Ningún sondeo permanente de CPU para tacto, mando, animaciones o carpetas.
- Configuración portable junto al ejecutable.
- Compatibilidad con `.lnk` e iconos personalizados.
- Interfaz usable con pantalla táctil y escalado alto.
- UAC `asInvoker` y un único bloque UAC en el manifiesto.
- Las seis DLL permanentes actuales, salvo justificación técnica documentada.

## Compilación obligatoria

El cambio debe compilar sin advertencias:

```bat
scripts\build_x64.bat
scripts\analyze.bat
scripts\verify_binary.bat
```

Los scripts no deben depender de rutas locales fijas. Usa rutas relativas al repositorio y conserva `/manifestuac:no`.

## Pruebas mínimas

Comprueba, cuando sea posible:

1. Inicio y cierre normales.
2. Lectura de varias carpetas con `.lnk`.
3. Iconos personalizados y ausencia de flecha superpuesta.
4. Tema transparente y tema de color.
5. Movimiento y redimensionamiento mediante modo edición.
6. Configuración en orientación horizontal y vertical.
7. Escalado de Windows diferente de 100 %.
8. Apertura de un acceso con y sin animación.
9. Sonido WAV activado y desactivado.
10. Reinicio de Explorer y recuperación del icono de bandeja.

## Estilo

- Cuatro espacios, sin tabuladores.
- Compilación estricta con `-Wall -Wextra -Werror` o `/W4 /WX`.
- No ocultes errores con conversiones o pragmas generales.
- Libera todos los objetos GDI, handles, módulos y memoria en la misma ruta de propiedad.
- Documenta cualquier temporizador, hilo o DLL nueva y explica su estado en reposo.

## Documentación y versión

Actualiza según corresponda:

- `CHANGELOG.md`.
- `README.md` y `README.en.md`.
- la documentación afectada en `docs/`.
- `VERSION` y `src/app.manifest` cuando cambie la versión.
- `RELEASE_NOTES.md` antes de crear una etiqueta.

## Pull request

Incluye una descripción clara, pruebas ejecutadas, capturas cuando el cambio sea visual y resultados de consumo cuando modifique temporizadores, hilos, superficies o dependencias.
