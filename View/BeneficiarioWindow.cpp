#include "BeneficiarioWindow.h"
#include "RegistroVehiculoPage.h"
#include "UiUtils.h"
#include "VehiculosPage.h"

BeneficiarioWindow::BeneficiarioWindow(QWidget* parent)
    : BaseWindow(parent), paginaRegistro(new RegistroVehiculoPage), paginaVehiculos(new VehiculosPage) {
    setWindowTitle("UPARK - Beneficiario");
    const int iRegistro = agregarPagina("Registro", "registro", paginaRegistro);
    agregarPagina("Expediente", "expediente", paginaVehiculos);
    auto* avisos = ui::label("Por el momento no hay convocatoria vigente", "lblVacio");
    avisos->setAlignment(Qt::AlignCenter);
    agregarPagina("Avisos", "avisos_incidencias", avisos);
    connect(paginaVehiculos, &VehiculosPage::agregarRequested, this,
            [this, iRegistro] { mostrarPagina(iRegistro); });
}
