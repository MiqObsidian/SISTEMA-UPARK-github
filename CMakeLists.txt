
cmake_minimum_required(VERSION 3.20) # Establecemos la versión mínima de CMake

project(SistemaUPark) # Definimos el nombre del proyecto

set(CMAKE_CXX_STANDARD 17) # Indicaremos a partir de que versión de c++
                           # se puede compilar el código, en este caso de la 17 en adelante

set(CMAKE_CXX_STANDARD_REQUIRED ON) # Obligamos a que sea la versión 17

add_executable(SistemaUPark  # Aqui le indicamos a CMake cree el ejecutable llamado "SistemaUPark"
    main.cpp                 # a partir del archivo main.cpp
                             # Con forme añadamos más archivos ".cpp", los iremos poniendo en esta parte
    Model/Usuario.h
    Model/Usuario.cpp
    Model/CuentaPerfil.h
    Model/CuentaPerfil.cpp
    Model/Estudiante.h
    Model/Estudiante.cpp
    Model/Docente.h
    Model/Docente.cpp
    Model/Operador.h
    Model/Operador.cpp
    Model/Admin.h
    Model/Admin.cpp
    Model/Vehiculo.h
    Model/Vehiculo.cpp
    Model/Cajon.h
    Model/Cajon.cpp
    Model/Incidencia.h
    Model/Incidencia.cpp
    Model/Registro.h
    Model/Registro.cpp
    Database/ConexionBD.h
    Database/ConexionBD.cpp
    Database/Sentencia.h
    Database/Sentencia.cpp
)                            # Los archivos ".h" no es necesario incluirlo, pero se puede hacer

target_link_libraries(SistemaUPark odbc32)
