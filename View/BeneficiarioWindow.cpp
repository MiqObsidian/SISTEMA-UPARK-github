#include "BeneficiarioWindow.h"
#include "RegistroVehiculoPage.h"
#include "UiUtils.h"
#include "VehiculosPage.h"

BeneficiarioWindow::BeneficiarioWindow(QWidget* parent)
    : BaseWindow(parent), paginaRegistro(new RegistroVehiculoPage), paginaVehiculos(new VehiculosPage) {
    setWindowTitle("UPARK - Beneficiario");
    const int iRegistro = agregarPagina("Registro", "registro", paginaRegistro);
    agregarPagina("Expediente", "expediente", paginaVehiculos);
    auto* avisos = ui::label("Sin avisos.", "lblVacio");   // pantalla aún sin diseño en Figma
    avisos->setAlignment(Qt::AlignCenter);
    agregarPagina("Avisos", "avisos_incidencias", avisos);
    connect(paginaVehiculos, &VehiculosPage::agregarRequested, this,
            [this, iRegistro] { mostrarPagina(iRegistro); });
}
