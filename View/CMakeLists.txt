# Capa View de UPARK (Qt Widgets). Se agrega desde el CMakeLists.txt raíz con add_subdirectory(View).
find_package(Qt6 REQUIRED COMPONENTS Widgets)
qt_standard_project_setup()
set(CMAKE_AUTORCC ON)   # necesario para compilar resources.qrc

qt_add_library(upark_view STATIC
    ViewTypes.h UiUtils.h
    BaseWindow.h BaseWindow.cpp
    BackgroundFrame.h BackgroundFrame.cpp
    RegistroVehiculoPage.h RegistroVehiculoPage.cpp
    VehiculosPage.h VehiculosPage.cpp
    HistorialPage.h HistorialPage.cpp
    AltasBajasPage.h AltasBajasPage.cpp
    ZonasPage.h ZonasPage.cpp
    BeneficiarioWindow.h BeneficiarioWindow.cpp
    AdminWindow.h AdminWindow.cpp
    Overlay.h Overlay.cpp
    LoginWindow.h LoginWindow.cpp
    BienvenidaWindow.h BienvenidaWindow.cpp
    RegistroBeneficiarioWindow.h RegistroBeneficiarioWindow.cpp
    DashboardPage.h DashboardPage.cpp
    RegistrarEntradaPage.h RegistrarEntradaPage.cpp
    VehiculosDentroPage.h VehiculosDentroPage.cpp
    RegistrarSalidaPage.h RegistrarSalidaPage.cpp
    IncidenciasPage.h IncidenciasPage.cpp
    OperadorWindow.h OperadorWindow.cpp
)
target_include_directories(upark_view PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(upark_view PUBLIC Qt6::Widgets)

# El .qrc se enlaza en cada ejecutable para que Qt registre los recursos.
set(UPARK_QRC ${CMAKE_CURRENT_SOURCE_DIR}/resources/resources.qrc CACHE INTERNAL "")

# Vista previa sin base de datos
qt_add_executable(upark_demo demo/main_demo.cpp ${UPARK_QRC})
target_link_libraries(upark_demo PRIVATE upark_view upark_core)
