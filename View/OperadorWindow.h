#pragma once
#include "BaseWindow.h"
class DashboardPage;
class IncidenciasPage;
class RegistrarEntradaPage;
class RegistrarSalidaPage;
class VehiculosDentroPage;
class ZonasPage;
class Aplicacion;

// Perfil Operador: Dashboard, Registrar entrada, Vehículos dentro, Registrar salida, Mapa, Incidencias.
class OperadorWindow : public BaseWindow {
    Q_OBJECT
public:
    explicit OperadorWindow(QWidget* parent = nullptr);
    void conectarBackend(Aplicacion& backend);
    DashboardPage* dashboard() const { return paginaDashboard; }
    RegistrarEntradaPage* registrarEntrada() const { return paginaEntrada; }
    VehiculosDentroPage* vehiculosDentro() const { return paginaDentro; }
    RegistrarSalidaPage* registrarSalida() const { return paginaSalida; }
    ZonasPage* mapa() const { return paginaMapa; }
    IncidenciasPage* incidencias() const { return paginaIncidencias; }

private:
    DashboardPage* paginaDashboard;
    RegistrarEntradaPage* paginaEntrada;
    VehiculosDentroPage* paginaDentro;
    RegistrarSalidaPage* paginaSalida;
    ZonasPage* paginaMapa;
    IncidenciasPage* paginaIncidencias;
    int idxDashboard = 0, idxEntrada = 1, idxDentro = 2, idxSalida = 3, idxMapa = 4, idxIncidencias = 5;
    int paginaEstancias_ = 1;
};
