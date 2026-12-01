# SGTE-UNSA-Lab: Sistema de Gestion de Tramites y Expedientes Academicos

Repositorio de desarrollo incremental para el proyecto SGTE-UNSA en C++20, Qt 6 Widgets y CMake.

## Estructura

- `teo/lab10/`: Prototipo inicial con arquitectura MVC, jerarquia polimorfica `Tramite`, `TramiteFactory` (Factory Method), persistencia CSV basica y pruebas unitarias sin GUI (`v0.5.0-lab10`).
- `teo/lab11/`: Implementacion completa con cuatro patrones GoF (`Factory Method`, `Strategy`, `Decorator`, `Singleton`), plantilla `Repositorio<T>` con algoritmos STL y lambdas, auditoria concurrente con control de carreras, suite `TestsSgTe` y benchmark reproducible (`v1.0.0`).

## Requisitos

- Compilador C++20 (MinGW GCC 13.1.0 o equivalente)
- Qt 6.12.0 (`Core`, `Widgets`, `Test`)
- CMake >= 3.16 y Ninja
- Python 3.12 (para el script de analisis estadistico en `teo/lab11/experimentos/`)

## Compilacion rapida (fuera del arbol)

```powershell
cmake -S teo/lab10 -B teo/lab10/build -G Ninja
cmake --build teo/lab10/build
ctest --test-dir teo/lab10/build --output-on-failure
```

Para la version completa en `teo/lab11/`, seguir las instrucciones especificas en `teo/lab11/README.md`.
