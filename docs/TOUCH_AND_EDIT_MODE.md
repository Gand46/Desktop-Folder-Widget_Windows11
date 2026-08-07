# Control táctil y modo edición

## Formas de entrar o salir

1. Botón táctil de la esquina superior derecha.
2. Mantener pulsado un icono durante aproximadamente 700 ms.
3. Toque o clic izquierdo en el icono de bandeja.
4. Ejecutar `DesktopFolderWidget.exe --edit`.
5. Atajo opcional `Ctrl + Shift + F12`.

## Durante la edición

- El contorno azul indica que la superficie completa está capturando entrada.
- Arrastrar cualquier punto mueve el widget.
- La esquina inferior derecha dispone de una zona táctil de 52 px lógicos para redimensionar.
- Un doble toque sale del modo.
- El bloqueo normal se ignora temporalmente, pero la preferencia `Locked` no se pierde.

La capa de captura tiene una opacidad mínima para que Windows detecte los píxeles transparentes. Se destruye completamente al salir, de modo que los clics vuelven a atravesar las zonas vacías hacia el escritorio.

## Configuración táctil

La ventana de configuración:

- detecta el área de trabajo del monitor del widget;
- deja un margen de seguridad;
- respeta la barra de tareas;
- puede redimensionarse y maximizarse;
- reordena controles cuando el ancho es reducido;
- compacta márgenes y oculta ayuda secundaria antes de ocultar controles funcionales;
- mantiene Guardar y Cancelar visibles.

## Legion Go S

Para uso sin teclado se recomienda mantener activo al menos uno de estos métodos:

- botón táctil;
- pulsación prolongada;
- icono de bandeja;
- acceso directo a `--edit` asignado a un botón mediante el software de control elegido por el usuario.

La aplicación no consulta XInput de forma permanente.
