cmake_minimum_required(VERSION 3.20)
project(SistemaUPark)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)
qt_standard_project_setup()
set(CMAKE_AUTORCC ON)

# NOTA: los archivos .h se listan junto a sus .cpp para que Qt Creator
# los muestre en el árbol del proyecto (si no se listan, no aparecen).

# ---------- Model ----------
set(UPARK_MODEL
    Model/CuentaPerfil.h Model/CuentaPerfil.cpp
    Model/Usuario.h      Model/Usuario.cpp
    Model/Estudiante.h   Model/Estudiante.cpp
    Model/Docente.h      Model/Docente.cpp
    Model/Operador.h     Model/Operador.cpp
    Model/Admin.h        Model/Admin.cpp
    Model/Vehiculo.h     Model/Vehiculo.cpp
    Model/Cajon.h        Model/Cajon.cpp
    Model/Incidencia.h   Model/Incidencia.cpp
    Model/Registro.h     Model/Registro.cpp
)

# ---------- DTO (solo encabezados) ----------
set(UPARK_DTO
    DTO/BeneficiarioDTO.h DTO/CajonDTO.h DTO/CuentaDTO.h DTO/HistorialDTO.h
    DTO/IncidenciaDTO.h DTO/MovimientoDTO.h DTO/RegistroDTO.h DTO/ResultadoDTO.h
    DTO/ResumenDTO.h DTO/VehiculoDTO.h DTO/ZonaDTO.h
)

# ---------- Database ----------
set(UPARK_DATABASE
    Database/ConexionBD.h Database/ConexionBD.cpp
    Database/Sentencia.h  Database/Sentencia.cpp
)

# ---------- Repository ----------
set(UPARK_REPOSITORY
    Repository/BeneficiarioRepository.h Repository/BeneficiarioRepository.cpp
    Repository/VehiculoRepository.h     Repository/VehiculoRepository.cpp
    Repository/CajonRepository.h        Repository/CajonRepository.cpp
    Repository/RegistroRepository.h     Repository/RegistroRepository.cpp
    Repository/CuentaRepository.h       Repository/CuentaRepository.cpp
    Repository/IncidenciaRepository.h   Repository/IncidenciaRepository.cpp
)

# ---------- Service ----------
set(UPARK_SERVICE
    Service/ServiceUtil.h
    Service/PasswordHasher.h      Service/PasswordHasher.cpp
    Service/AccesoService.h       Service/AccesoService.cpp
    Service/AuthService.h         Service/AuthService.cpp
    Service/BeneficiarioService.h Service/BeneficiarioService.cpp
    Service/VehiculoService.h     Service/VehiculoService.cpp
    Service/CajonService.h        Service/CajonService.cpp
    Service/IncidenciaService.h   Service/IncidenciaService.cpp
    Service/DashboardService.h    Service/DashboardService.cpp
)

# ---------- Controller ----------
set(UPARK_CONTROLLER
    Controller/ControllerUtil.h
    Controller/Sesion.h                 Controller/Sesion.cpp
    Controller/AuthController.h         Controller/AuthController.cpp
    Controller/AccesoController.h       Controller/AccesoController.cpp
    Controller/BeneficiarioController.h Controller/BeneficiarioController.cpp
    Controller/CajonController.h        Controller/CajonController.cpp
    Controller/IncidenciaController.h   Controller/IncidenciaController.cpp
    Controller/Aplicacion.h             Controller/Aplicacion.cpp
    Controller/DashboardController.h    Controller/DashboardController.cpp
)

# Backend (sin Qt)
add_library(upark_core STATIC
    ${UPARK_MODEL}
    ${UPARK_DTO}
    ${UPARK_DATABASE}
    ${UPARK_REPOSITORY}
    ${UPARK_SERVICE}
    ${UPARK_CONTROLLER}
)
target_include_directories(upark_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_definitions(upark_core PUBLIC NOMINMAX)
target_link_libraries(upark_core PUBLIC odbc32 bcrypt)

# Interfaz gráfica (carpeta View/ con su propio CMakeLists.txt)
add_subdirectory(View)

# ---------- Presenter + ejecutable principal ----------
qt_add_executable(SistemaUPark
    main.cpp
    Presenter/DashboardPresenter.h  Presenter/DashboardPresenter.cpp
    Presenter/HistorialPresenter.h  Presenter/HistorialPresenter.cpp
    Presenter/AltasBajasPresenter.h Presenter/AltasBajasPresenter.cpp
    Presenter/MapaPresenter.h       Presenter/MapaPresenter.cpp
    ${UPARK_QRC}
)
target_link_libraries(SistemaUPark PRIVATE upark_view upark_core Qt6::Widgets)
