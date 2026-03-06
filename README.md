# TP Final POO - Sistema de Ventas (C++/wxWidgets)

Aplicacion de escritorio para gestion de ventas, productos, variantes (color/talle), carrito e historial de ventas.

## Contenido del repositorio

- Codigo fuente C++ (`*.cpp`, `*.h`)
- Proyecto de IDE (`*.zpr`)
- Scripts de instalador en `installer/`
- Script utilitario para limpieza de comentarios en `scripts/`

## Requisitos

- Windows
- Compilador MinGW/GCC compatible con wxWidgets
- wxWidgets 3.1.x (segun DLL usadas en el proyecto)
- Opcional para instalador: `IExpress` (incluido en Windows)

## Compilacion y ejecucion

1. Abrir el proyecto (`Ultima_version_Tp_POO.zpr`) en tu IDE.
2. Compilar en `Release`.
3. Ejecutar el binario generado (por ejemplo en `release.w32`).

## Instalador

El repo incluye estructura para generar un instalador EXE con interfaz (seleccion de carpeta destino):

- Script de build: `installer/build_installer.ps1`
- UI de instalacion: `installer/staging/install.ps1`

Generar instalador:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File installer\build_installer.ps1
```

Salida:

- `installer/dist/Instalador_SistemaVentas_UNL.exe`

## Estado de datos del proyecto

Los archivos de datos (`usuarios`, `productos`, `categorias`, `ventas`) fueron limpiados para no publicar registros personales/historicos.

## Recomendacion para GitHub

- Subir codigo fuente + scripts + README.
- No subir artefactos compilados ni datos locales de uso.
- Publicar ejecutables/instalador en **GitHub Releases**.
