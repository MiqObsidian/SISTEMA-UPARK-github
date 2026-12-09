#pragma once
#include "BaseWindow.h"
class AltasBajasPage;
class DashboardPage;
class HistorialPage;
class ZonasPage;
class RegistroBeneficiarioWindow;
class Aplicacion;

class AdminWindow : public BaseWindow {
    Q_OBJECT
public:
    explicit AdminWindow(QWidget* parent = nullptr);
    void conectarBackend(Aplicacion& backend);
    void conectarRegistroBeneficiario(Aplicacion& backend);
    void mostrarRegistroBeneficiario() { mostrarPagina(idxRegistroBeneficiario); }
    DashboardPage* dashboard() const { return paginaDashboard; }
    HistorialPage* historial() const { return paginaHistorial; }
    AltasBajasPage* altasBajas() const { return paginaAltasBajas; }
    RegistroBeneficiarioWindow* registroBeneficiario() const { return paginaRegistroBeneficiario; }
    ZonasPage* zonas() const { return paginaZonas; }

private:
    DashboardPage* paginaDashboard;
    int idxDashboard = 0, idxHistorial = 1, idxMapa = 3;
    HistorialPage* paginaHistorial;
    AltasBajasPage* paginaAltasBajas;
    RegistroBeneficiarioWindow* paginaRegistroBeneficiario;
    ZonasPage* paginaZonas;
    int idxRegistroBeneficiario = 0;
};
