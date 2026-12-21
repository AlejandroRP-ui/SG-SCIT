cmake_minimum_required(VERSION 3.14)
project(SGCICT LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Nucleo del sistema (clases del dominio + controlador SistemaCICT)
add_library(sgcict_core
    src/Tipos.cpp src/Usuarios.cpp src/Averias.cpp src/Recursos.cpp
    src/Tecnicos.cpp src/Reservas.cpp src/Informes.cpp src/Sistema.cpp)
target_include_directories(sgcict_core PUBLIC src)
if(NOT MSVC)
    target_compile_options(sgcict_core PUBLIC -Wall -Wextra -pedantic)
endif()

# Aplicacion de consola
add_executable(sg-cict src/main.cpp)
target_link_libraries(sg-cict PRIVATE sgcict_core)

# Pruebas unitarias (Google Test se descarga automaticamente)
option(SGCICT_BUILD_TESTS "Compilar las pruebas unitarias" ON)
if(SGCICT_BUILD_TESTS)
    include(FetchContent)
    FetchContent_Declare(googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip)
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)

    enable_testing()
    add_executable(sgcict_tests
        tests/test_registro.cpp tests/test_catalogo.cpp tests/test_reservas.cpp
        tests/test_estados_averias_informes.cpp)
    target_link_libraries(sgcict_tests PRIVATE sgcict_core GTest::gtest_main)
    include(GoogleTest)
    gtest_discover_tests(sgcict_tests)
endif()
