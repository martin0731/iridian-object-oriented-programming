cmake_minimum_required(VERSION 3.30)
project(intento_criatura)

set(CMAKE_CXX_STANDARD 20)

# Incluir carpetas de headers
include_directories(include)
include_directories(json)

add_executable(intento_criatura 
        src/main.cpp
        include/Criatura.h
        include/Mutante.h
        include/Regenerador.h
        include/Volador.h
        include/MutanteAlado.h
        include/Albo.h
        include/Mapa.h
        include/Utilidades.h
        include/Nodo.h
        json/JSON.h
        json/json.hpp)