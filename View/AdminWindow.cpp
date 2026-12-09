#include "AdminWindow.h"
#include "AltasBajasPage.h"
#include "BackendUi.h"
#include "DashboardPage.h"
#include "../DTO/BeneficiarioDTO.h"
#include "HistorialPage.h"
#include "RegistroBeneficiarioWindow.h"
#include "UiUtils.h"
#include "ZonasPage.h"

AdminWindow::AdminWindow(QWidget* parent)
    : BaseWindow(parent), paginaDashboard(new DashboardPage), paginaHistorial(new HistorialPage),
      paginaAltasBajas(new AltasBajasPage), paginaRegistroBeneficiario(new RegistroBeneficiarioWindow),
      paginaZonas(new ZonasPage) {
    setWindowTitle("UPARK - Administrador");
    idxDashboard = agregarPagina("Dashboard", "dashboard", paginaDashboard);
    idxHistorial = agregarPagina("Historial", "historial", paginaHistorial);
    agregarPagina("Altas/Bajas", "altas_bajas", paginaAltasBajas);
    idxRegistroBeneficiario = agregarPagina("Registrar beneficiario", "registro", paginaRegistroBeneficiario);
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

void AdminWindow::conectarRegistroBeneficiario(Aplicacion& backend) {
    connect(paginaRegistroBeneficiario, &RegistroBeneficiarioWindow::registrarseRequested, this,
            [this, &backend](const QString& nombre, const QString& apellido, const QString& rol,
                             const QString& identificador, const QString& correo, const QString& contrasena) {
        BeneficiarioDTO datos;
        datos.nombre = nombre.toLocal8Bit().toStdString();
        datos.apellido = apellido.toLocal8Bit().toStdString();
        datos.tipoBeneficiario = rol == "Alumno" ? "Estudiante" : "Docente";
        datos.identificadorInstitucional = identificador.toLocal8Bit().toStdString();
        datos.correo = correo.toLocal8Bit().toStdString();

        const ResultadoDTO resultado = backend.beneficiarios().registrar(datos, contrasena.toUtf8().toStdString());
        const QString mensaje = QString::fromLocal8Bit(resultado.mensaje.c_str());
        if (resultado.exito) {
            paginaRegistroBeneficiario->limpiarCampos();
            paginaRegistroBeneficiario->mostrarAviso(
                mensaje + " Folio: " + QString::fromLocal8Bit(resultado.dato.c_str()));
        } else {
            paginaRegistroBeneficiario->mostrarAviso(mensaje);
        }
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
