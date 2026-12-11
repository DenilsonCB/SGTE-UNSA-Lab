# SGTE-UNSA-Lab: Sistema de Gestion de Tramites y Expedientes Academicos

Repositorio de desarrollo incremental del sistema SGTE-UNSA en C++20, Qt 6 Widgets y CMake.

## Contenido del Repositorio

- `teo/lab10/` (`v0.5.0-lab10`): Prototipo inicial MVC con jerarquia polimorfica `Tramite`, `TramiteFactory` (Factory Method), repositorio con persistencia CSV basica y 4 pruebas unitarias sin GUI (`TestPrototipoMVC`).
- `teo/lab11/` (`v1.0.0`): Solucion completa con cuatro patrones GoF (`Factory Method`, `Strategy`, `Decorator`, `Singleton`), plantilla `Repositorio<T>` con STL y lambdas, auditoria concurrente (`QThread` y particionado `std::thread`), 10 pruebas unitarias sin GUI (`TestsSgTe`), benchmark (`BenchAuditoria`) y analisis estadistico en Python.

## Requisitos de Entorno

- Compilador C++20 (MinGW-w64 GCC 13.1.0 o superior)
- Qt 6.12.0 (`Core`, `Widgets`, `Test`)
- CMake >= 3.16 y Ninja
- Python 3.12 (opcional para `analizar_resultados.py`)

## Compilacion Rapida

```powershell
cmake -S teo/lab10 -B teo/lab10/build -G Ninja
cmake --build teo/lab10/build
ctest --test-dir teo/lab10/build --output-on-failure

cmake -S teo/lab11 -B teo/lab11/build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build teo/lab11/build
ctest --test-dir teo/lab11/build --output-on-failure
```

## Licencia

Codigo fuente publicado bajo licencia MIT (ver `LICENSE`).
