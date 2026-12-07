
cmake_minimum_required(VERSION 3.21)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_CXX_VISIBILITY_PRESET hidden)

project(Extreme-Mode VERSION 1.0.0)

# Incluir todos los archivos .cpp
file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS
    src/*.cpp
)

# Crear el mod
add_library(${PROJECT_NAME} SHARED ${SOURCES})

# Comprobar el SDK
if (NOT DEFINED ENV{GEODE_SDK})
    message(FATAL_ERROR "Geode SDK not found! Set GEODE_SDK.")
endif()

message(STATUS "Found Geode SDK: $ENV{GEODE_SDK}")

# Cargar Geode antes de configurar el mod
add_subdirectory($ENV{GEODE_SDK} ${CMAKE_CURRENT_BINARY_DIR}/geode)

# Configurar el mod
setup_geode_mod(${PROJECT_NAME})
