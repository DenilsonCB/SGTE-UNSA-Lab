# SGTE-UNSA - Prototipo MVC (teo/lab10)

Prototipo inicial del Sistema de Gestion de Tramites y Expedientes Academicos (SGTE-UNSA) en C++20, Qt 6 Widgets y CMake.

## Compilacion fuera del arbol y pruebas

```powershell
cmake -S teo/lab10 -B teo/lab10/build -G Ninja
cmake --build teo/lab10/build
ctest --test-dir teo/lab10/build --output-on-failure
```

Para iniciar la interfaz grafica:

```powershell
.\teo\lab10\build\SgTePrototipoMVC.exe
```

## Decisiones iniciales, riesgos y licencias

- **Separacion MVC:** `SgTeCoreLab10` enlaza unicamente `Qt6::Core`, permitiendo probar el dominio y el controlador sin interfaz grafica.
- **Patron creacional candidato:** `TramiteFactory` centraliza la creacion de subclases concretas (`TramiteMatricula`, `TramiteCartaPracticas`, `TramiteGradoBachiller`).
- **Riesgos identificados:** uso de tasas fijas sin estrategia de descuento, ausencia de recargo urgente desacoplado y persistencia sincrona en el hilo principal.
- **Licencias:** codigo del proyecto bajo licencia MIT (`../../LICENSE`); Qt 6 bajo LGPLv3; MinGW-w64 bajo licencia permisiva/ZPL y runtime GPL con excepcion; CMake bajo BSD-3-Clause.
- **Cronograma de evolucion:** semana 1 formulación y prototipo MVC (`v0.5.0-lab10`); semana 2 patrones GoF completos, plantilla STL, concurrencia, suite extendida y experimentacion (`v1.0.0`).
