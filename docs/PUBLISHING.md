# Publicar el proyecto en GitHub

## 1. Crear el repositorio

Crea un repositorio vacío, preferiblemente llamado `Desktop-Folder-Widget`. No agregues desde la web otro README, licencia o `.gitignore`, porque este paquete ya los incluye.

## 2. Inicializar y subir

Desde la raíz del proyecto:

```bat
git init
git branch -M main
git add .
git commit -m "Release v0.6.0"
git remote add origin URL_DEL_REPOSITORIO
git push -u origin main
```

## 3. Crear la etiqueta

```bat
git tag -a v0.6.0 -m "Desktop Folder Widget v0.6.0"
git push origin v0.6.0
```

El flujo `.github/workflows/release.yml` compila, valida, empaqueta y crea la Release para una etiqueta `v*` usando `RELEASE_NOTES.md`.

## 4. Publicación manual alternativa

También puedes crear la Release desde la interfaz de GitHub y adjuntar:

- `Desktop-Folder-Widget-v0.6.0-Windows11-x64.zip`;
- `DesktopFolderWidget-v0.6.0-Windows11-x64.exe`;
- `SHA256SUMS.txt`.

## 5. Antes de publicar

- Ejecuta `scripts\build_x64.bat`.
- Ejecuta `scripts\analyze.bat`.
- Ejecuta `scripts\verify_binary.bat`.
- Ejecuta `scripts\package_release.bat`.
- Prueba el paquete extraído en Windows 11.
- Revisa que `VERSION`, `src/app.manifest`, `CHANGELOG.md` y `RELEASE_NOTES.md` coincidan.
