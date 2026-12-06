cmake_minimum_required(VERSION 3.20) # Establecemos la versión mínima de CMake

project(SistemaUPark) # Definimos el nombre del proyecto

set(CMAKE_CXX_STANDARD 17) # Indicaremos a partir de que versión de c++
                           # se puede compilar el código, en este caso de la 17 en adelante

set(CMAKE_CXX_STANDARD_REQUIRED ON) # Obligamos a que sea la versión 17

add_executable(SistemaUPark  # Aqui le indicamos a CMake cree el ejecutable llamado "SistemaUPark"
    main.cpp

    # Model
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

    # Database
    Database/ConexionBD.h
    Database/ConexionBD.cpp
    Database/Sentencia.h
    Database/Sentencia.cpp

    # DTO
    DTO/ResultadoDTO.h
    DTO/BeneficiarioDTO.h
    DTO/VehiculoDTO.h
    DTO/CajonDTO.h
    DTO/RegistroDTO.h
    DTO/IncidenciaDTO.h
    DTO/CuentaDTO.h

    # Repository
    Repository/BeneficiarioRepository.h
    Repository/BeneficiarioRepository.cpp
    Repository/VehiculoRepository.h
    Repository/VehiculoRepository.cpp
    Repository/CajonRepository.h
    Repository/CajonRepository.cpp
    Repository/RegistroRepository.h
    Repository/RegistroRepository.cpp
    Repository/CuentaRepository.h
    Repository/CuentaRepository.cpp
    Repository/IncidenciaRepository.h
    Repository/IncidenciaRepository.cpp

    # Service
    Service/ServiceUtil.h
    Service/PasswordHasher.h
    Service/PasswordHasher.cpp
    Service/AccesoService.h
    Service/AccesoService.cpp
    Service/AuthService.h
    Service/AuthService.cpp
    Service/BeneficiarioService.h
    Service/BeneficiarioService.cpp
    Service/VehiculoService.h
    Service/VehiculoService.cpp
    Service/CajonService.h
    Service/CajonService.cpp
    Service/IncidenciaService.h
    Service/IncidenciaService.cpp

    # Controller
    Controller/Sesion.h
    Controller/Sesion.cpp
    Controller/ControllerUtil.h
    Controller/AuthController.h
    Controller/AuthController.cpp
    Controller/AccesoController.h
    Controller/AccesoController.cpp
    Controller/BeneficiarioController.h
    Controller/BeneficiarioController.cpp
    Controller/CajonController.h
    Controller/CajonController.cpp
    Controller/IncidenciaController.h
    Controller/IncidenciaController.cpp
    Controller/Aplicacion.h
    Controller/Aplicacion.cpp
)                            # Los archivos ".h" no es necesario incluirlo, pero se puede hacer

# odbc32: conexion a SQL Server | bcrypt: hash de contrasenas (Windows)
target_link_libraries(SistemaUPark odbc32 bcrypt)