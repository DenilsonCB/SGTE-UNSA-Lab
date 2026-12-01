cmake_minimum_required(VERSION 3.16)

project(SgTePrototipoMVC VERSION 0.5.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Widgets Test)

add_library(SgTeCoreLab10 STATIC
    src/modelo/Excepciones.h
    src/modelo/Tramite.h
    src/modelo/Tramite.cpp
    src/modelo/TramiteFactory.h
    src/modelo/TramiteFactory.cpp
    src/modelo/RepositorioTramites.h
    src/controlador/ControladorTramites.h
    src/controlador/ControladorTramites.cpp
)

target_include_directories(SgTeCoreLab10 PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(SgTeCoreLab10 PUBLIC
    Qt6::Core
)

add_executable(SgTePrototipoMVC
    src/main.cpp
    src/vista/MainWindow.h
    src/vista/MainWindow.cpp
)

target_link_libraries(SgTePrototipoMVC PRIVATE
    SgTeCoreLab10
    Qt6::Widgets
)

enable_testing()

add_executable(TestPrototipoMVC
    tests/tst_prototipo.cpp
)

target_link_libraries(TestPrototipoMVC PRIVATE
    SgTeCoreLab10
    Qt6::Test
)

add_test(NAME TestPrototipoMVC COMMAND TestPrototipoMVC)
