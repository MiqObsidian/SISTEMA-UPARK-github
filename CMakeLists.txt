cmake_minimum_required(VERSION 3.20)
project(SistemaUPark)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)
qt_standard_project_setup()
set(CMAKE_AUTORCC ON)

# Backend (sin Qt): todo lo que ya tenían, menos main.cpp
add_library(upark_core STATIC
    Model/Usuario.cpp Model/CuentaPerfil.cpp Model/Estudiante.cpp Model/Docente.cpp
    Model/Operador.cpp Model/Admin.cpp Model/Vehiculo.cpp Model/Cajon.cpp
    Model/Incidencia.cpp Model/Registro.cpp
    Database/ConexionBD.cpp Database/Sentencia.cpp
    Repository/BeneficiarioRepository.cpp Repository/VehiculoRepository.cpp
    Repository/CajonRepository.cpp Repository/RegistroRepository.cpp
    Repository/CuentaRepository.cpp Repository/IncidenciaRepository.cpp
    Service/PasswordHasher.cpp Service/AccesoService.cpp Service/AuthService.cpp
    Service/BeneficiarioService.cpp Service/VehiculoService.cpp
    Service/CajonService.cpp Service/IncidenciaService.cpp
    Controller/Sesion.cpp Controller/AuthController.cpp Controller/AccesoController.cpp
    Controller/BeneficiarioController.cpp Controller/CajonController.cpp
    Controller/IncidenciaController.cpp Controller/Aplicacion.cpp
    Service/DashboardService.cpp
    Controller/DashboardController.cpp
)
target_include_directories(upark_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_definitions(upark_core PUBLIC NOMINMAX)
target_link_libraries(upark_core PUBLIC odbc32 bcrypt)

# Interfaz gráfica (carpeta View/ con su propio CMakeLists.txt)
add_subdirectory(View)

qt_add_executable(SistemaUPark main.cpp Presenter/DashboardPresenter.cpp Presenter/HistorialPresenter.cpp
    Presenter/AltasBajasPresenter.cpp Presenter/MapaPresenter.cpp ${UPARK_QRC})
target_link_libraries(SistemaUPark PRIVATE upark_view upark_core Qt6::Widgets)