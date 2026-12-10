#include "AdminWindow.h"
#include "AltasBajasPage.h"
#include "BackendUi.h"
#include "DashboardPage.h"
#include "HistorialPage.h"
#include "UiUtils.h"
#include "ZonasPage.h"

AdminWindow::AdminWindow(QWidget* parent)
    : BaseWindow(parent), paginaDashboard(new DashboardPage), paginaHistorial(new HistorialPage),
      paginaAltasBajas(new AltasBajasPage), paginaZonas(new ZonasPage) {
    setWindowTitle("UPARK - Administrador");
    idxDashboard = agregarPagina("Dashboard", "dashboard", paginaDashboard);
    idxHistorial = agregarPagina("Historial", "historial", paginaHistorial);
    agregarPagina("Altas/Bajas", "altas_bajas", paginaAltasBajas);
    // En Figma el menú dice "Mapa de estacionamiento"; es la pantalla "Gestión de zonas".
    idxMapa = agregarPagina("Mapa de\nestacionamiento", "mapa", paginaZonas);
    auto* avisos = ui::label("Por el momento no hay convocatoria vigente", "lblVacio");
    avisos->setAlignment(Qt::AlignCenter);
    agregarPagina("Avisos", "avisos_incidencias", avisos);

    // Accesos rápidos del dashboard hacia pantallas del administrador (entrada/salida son del operador).
    connect(paginaDashboard, &DashboardPage::accionRequested, this, [this](const QString& k) {
        if (k == "mapa") mostrarPagina(idxMapa);
        else if (k == "dentro") mostrarPagina(idxHistorial);
    });
}

void AdminWindow::conectarBackend(Aplicacion& backend) {
    connect(this, &BaseWindow::paginaCambiada, this, [this, &backend](int indice) {
        if (indice == idxDashboard) {
            ui_backend::actualizarDashboard(backend, paginaDashboard, this);
        }
    });
    ui_backend::actualizarDashboard(backend, paginaDashboard, this);
}
