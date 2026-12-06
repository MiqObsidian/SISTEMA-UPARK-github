#include "OperadorWindow.h"
#include "DashboardPage.h"
#include "IncidenciasPage.h"
#include "RegistrarEntradaPage.h"
#include "RegistrarSalidaPage.h"
#include "VehiculosDentroPage.h"
#include "ZonasPage.h"

OperadorWindow::OperadorWindow(QWidget* parent)
    : BaseWindow(parent), paginaDashboard(new DashboardPage), paginaEntrada(new RegistrarEntradaPage),
      paginaDentro(new VehiculosDentroPage), paginaSalida(new RegistrarSalidaPage), paginaMapa(new ZonasPage),
      paginaIncidencias(new IncidenciasPage) {
    setWindowTitle("UPARK - Operador");
    paginaMapa->setModoLectura(true);   // el operador consulta el mapa; la distribución es del administrador
    idxDashboard = agregarPagina("Dashboard", "dashboard", paginaDashboard);
    idxEntrada = agregarPagina("Registrar entrada", "registrar_entrada", paginaEntrada);
    idxDentro = agregarPagina("Vehículos dentro", "vehiculos", paginaDentro);
    idxSalida = agregarPagina("Registrar salida", "registrar_salida", paginaSalida);
    idxMapa = agregarPagina("Mapa de\nestacionamiento", "mapa", paginaMapa);
    agregarPagina("Incidencias", "avisos_incidencias", paginaIncidencias);

    connect(paginaDashboard, &DashboardPage::accionRequested, this, [this](const QString& k) {
        mostrarPagina(k == "entrada" ? idxEntrada : k == "salida" ? idxSalida : k == "mapa" ? idxMapa : idxDentro);
    });
    connect(paginaEntrada, &RegistrarEntradaPage::irDashboardRequested, this, [this] { mostrarPagina(idxDashboard); });
    connect(paginaSalida, &RegistrarSalidaPage::verVehiculosDentroRequested, this, [this] { mostrarPagina(idxDentro); });
}
