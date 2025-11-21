cmake_minimum_required(VERSION 3.12)
project(ProcesamientoExamen)

# Establece el estándar C++ a C++14 o superior (el código funciona con C++11, pero 14 es un buen valor predeterminado)
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Busca el paquete de OpenCV
# Reemplaza [VERSION] con la versión que tengas instalada si es necesario (e.g., 4.5.0)
find_package(OpenCV REQUIRED)

if(OpenCV_FOUND)
    message(STATUS "OpenCV encontrada (versión ${OpenCV_VERSION_STRING})")
    
    # Define el nombre de tu ejecutable y el archivo fuente
    add_executable(detector_ruido main.cpp)

    # Enlaza las bibliotecas de OpenCV al ejecutable
    target_link_libraries(detector_ruido PRIVATE ${OpenCV_LIBS})

else()
    message(FATAL_ERROR "OpenCV no se encontró. Asegúrate de que esté instalada y accesible para CMake.")
endif()

