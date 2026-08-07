# Solución de problemas

## “La configuración en paralelo no es correcta”

La v0.2 tuvo un manifiesto UAC duplicado. La corrección consiste en enlazar el manifiesto fuente con `/manifestuac:no`. Usa el EXE v0.6.0 oficial o recompila con los scripts del repositorio. No es un problema de .NET ni del Visual C++ Redistributable.

## El widget transparente no se puede mover

Activa el modo edición con el botón azul, pulsación prolongada, bandeja o `DesktopFolderWidget.exe --edit`. El contorno azul hace interactiva toda la superficie. Arrastra y luego toca la marca verde para salir.

## La configuración se sale de la pantalla

Confirma que el archivo sea v0.6.0. Esta versión limita la ventana al área útil y adapta su distribución. Prueba cerrar y abrir Configuración después de cambiar resolución u orientación. Indica DPI, resolución y posición de la barra de tareas al reportar una regresión.

## No aparecen accesos

- La carpeta debe existir.
- Los archivos deben tener extensión `.lnk`.
- No se recorren subcarpetas.
- Usa `Actualizar` desde el menú.
- Comprueba la ruta en la página Carpetas.

## No aparece el icono personalizado

Abre las propiedades del `.lnk`, confirma la ruta del icono y guarda. El widget recibe eventos de cambio; también puedes usar Actualizar. Los iconos ubicados en unidades desconectadas o recursos eliminados no pueden extraerse.

## El WAV no suena

- Activa Sonido.
- Usa un archivo `.wav` local válido.
- Pulsa Probar.
- Comprueba que la ruta relativa se resuelva desde la carpeta del EXE.
- MP3 no está admitido para evitar un motor multimedia adicional.

## SmartScreen o advertencia de archivo desconocido

El ejecutable no está firmado digitalmente. Comprueba la suma SHA-256 publicada y descarga solo desde el repositorio o Release legítimo. Una advertencia de reputación no implica por sí misma que falte una dependencia.

## El icono de bandeja desaparece

Tras reiniciar Explorer, el controlador procesa `TaskbarCreated` y vuelve a registrarlo. Espera unos segundos. Windows también puede ocultarlo dentro del área expandida de la bandeja.

## Consumo inesperado

Desactiva temporalmente animación, sonido, sombra y bandeja; comprueba que no esté abierto Configuración ni activo el modo edición. Informa el working set, CPU, cantidad de accesos, tamaño de icono y DPI.
