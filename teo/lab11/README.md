# SGTE-UNSA - Implementacion Completa y Experimentacion (teo/lab11)

Sistema de Gestion de Tramites y Expedientes Academicos (SGTE-UNSA) en C++20, Qt 6 Widgets y CMake.

## Arquitectura y Caracteristicas

- **MVC desacoplado:** `SgTeCore` enlaza unicamente `Qt6::Core` y `Threads::Threads`; `MainWindow` recibe vistas `const` (`std::shared_ptr<const Tramite>`) mediante `signals` y `slots`.
- **POO avanzada:** jerarquia polimorfica `Tramite`, `std::shared_ptr`, plantilla `Repositorio<T>` con algoritmos STL y lambdas (`find_if`, `copy_if`, `count_if`, `accumulate`, `sort`, `remove_if`, `for_each`), excepciones de dominio y sobrecarga de `operator<`, `operator==` y `friend operator<<`.
- **Cuatro patrones GoF:** `TramiteFactory` (Factory Method), `TramiteUrgenteDecorator` (Decorator), `IEstrategiaTasa` (Strategy) y `ConfiguracionUNSA` (Singleton).
- **Concurrencia sin carreras:** `HiloProcesador` (`QThread` sobre snapshot inmutable con `EvaluadorPrioridadFunctor` y cancelacion controlada) y `AuditoriaConcurrente` (particionado paralelo con `std::thread` y reduccion determinista).

## Compilacion, Pruebas y Experimentos

```powershell
cmake -S teo/lab11 -B teo/lab11/build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build teo/lab11/build
ctest --test-dir teo/lab11/build --output-on-failure
```

Ejecucion de la interfaz grafica y del benchmark reproducible:

```powershell
.\teo\lab11\build\SGTE_UNSA.exe
.\teo\lab11\build\BenchAuditoria.exe
python teo/lab11/experimentos/analizar_resultados.py
```

Los datos crudos del experimento se almacenan en `experimentos/datos/resultados_auditoria.csv`.
