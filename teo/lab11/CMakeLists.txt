cmake_minimum_required(VERSION 3.16)

project(SGTE_UNSA VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Widgets Test)
find_package(Threads REQUIRED)

add_library(SgTeCore STATIC
    src/modelo/Excepciones.h
    src/modelo/ConfiguracionUNSA.h
    src/modelo/EstrategiaTasa.h
    src/modelo/Tramite.h
    src/modelo/Tramite.cpp
    src/modelo/Repositorio.h
    src/controlador/ControladorTramites.h
    src/controlador/ControladorTramites.cpp
    src/controlador/AuditoriaConcurrente.h
    src/controlador/AuditoriaConcurrente.cpp
    src/controlador/HiloProcesador.h
    src/controlador/HiloProcesador.cpp
)

target_include_directories(SgTeCore PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(SgTeCore PUBLIC
    Qt6::Core
    Threads::Threads
)

add_executable(SGTE_UNSA
    src/main.cpp
    src/vista/MainWindow.h
    src/vista/MainWindow.cpp
)

target_link_libraries(SGTE_UNSA PRIVATE
    SgTeCore
    Qt6::Widgets
)

add_executable(BenchAuditoria
    experimentos/bench_auditoria.cpp
)

target_compile_definitions(BenchAuditoria PRIVATE
    SGTE_LAB11_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}"
)

target_link_libraries(BenchAuditoria PRIVATE
    SgTeCore
)

enable_testing()

add_executable(TestsSgTe
    tests/tst_sgte.cpp
)

target_link_libraries(TestsSgTe PRIVATE
    SgTeCore
    Qt6::Test
)

add_test(NAME TestsSgTe COMMAND TestsSgTe)
