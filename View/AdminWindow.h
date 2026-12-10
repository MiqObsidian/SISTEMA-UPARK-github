#pragma once
#include "BaseWindow.h"
class AltasBajasPage;
class DashboardPage;
class HistorialPage;
class ZonasPage;
class Aplicacion;

class AdminWindow : public BaseWindow {
    Q_OBJECT
public:
    explicit AdminWindow(QWidget* parent = nullptr);
    void conectarBackend(Aplicacion& backend);
    DashboardPage* dashboard() const { return paginaDashboard; }
    HistorialPage* historial() const { return paginaHistorial; }
    AltasBajasPage* altasBajas() const { return paginaAltasBajas; }
    ZonasPage* zonas() const { return paginaZonas; }

private:
    DashboardPage* paginaDashboard;
    int idxDashboard = 0, idxHistorial = 1, idxMapa = 3;
    HistorialPage* paginaHistorial;
    AltasBajasPage* paginaAltasBajas;
    ZonasPage* paginaZonas;
};
