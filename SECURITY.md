# Política de seguridad

## Versiones atendidas

La rama 0.6.x es la línea actualmente documentada en este repositorio. Las versiones anteriores pueden recibir correcciones únicamente cuando el cambio sea pequeño y no implique mantener dos arquitecturas.

## Reportar una vulnerabilidad

Usa una advertencia privada de seguridad de GitHub cuando esté disponible. No publiques rutas, archivos de prueba o instrucciones explotables en una incidencia pública antes de coordinar la corrección.

Incluye:

- versión exacta;
- versión de Windows;
- pasos mínimos de reproducción;
- impacto;
- archivos `.lnk` o configuración de ejemplo, eliminando datos personales;
- propuesta de mitigación, cuando exista.

## Superficie del programa

Desktop Folder Widget no usa red ni telemetría. Procesa archivos locales `.lnk`, rutas de carpetas, iconos y un WAV opcional. Aun así, un acceso directo puede ejecutar el destino configurado por el usuario; solo deben agregarse accesos provenientes de una fuente confiable.
