#include "AdminWindow.h"
#include "AltasBajasPage.h"
#include "BackendUi.h"
#include "DashboardPage.h"
#include "../DTO/BeneficiarioDTO.h"
#include "HistorialPage.h"
#include "RegistroBeneficiarioWindow.h"
#include "RegistroVehiculoPage.h"
#include "UiUtils.h"
#include "ZonasPage.h"
#include "../DTO/VehiculoDTO.h"

AdminWindow::AdminWindow(QWidget* parent)
    : BaseWindow(parent), paginaDashboard(new DashboardPage), paginaHistorial(new HistorialPage),
      paginaAltasBajas(new AltasBajasPage), paginaRegistroBeneficiario(new RegistroBeneficiarioWindow),
      paginaRegistroVehiculo(new RegistroVehiculoPage), paginaZonas(new ZonasPage) {
    setWindowTitle("UPARK - Administrador");
    idxDashboard = agregarPagina("Dashboard", "dashboard", paginaDashboard);
    idxHistorial = agregarPagina("Historial", "historial", paginaHistorial);
    agregarPagina("Altas/Bajas", "altas_bajas", paginaAltasBajas);
    idxRegistroBeneficiario = agregarPagina("Registrar beneficiario", "registro", paginaRegistroBeneficiario);
    idxRegistroVehiculo = agregarPagina("Registrar vehículo", "vehiculo", paginaRegistroVehiculo);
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
            paginaRegistroVehiculo->limpiar();
            paginaRegistroVehiculo->setIdentificador(identificador);
            mostrarPagina(idxRegistroVehiculo);
            mostrarMensaje(mensaje + " Folio: " + QString::fromLocal8Bit(resultado.dato.c_str()) +
                           ". Ahora registra las placas del beneficiario.");
        } else {
            paginaRegistroBeneficiario->mostrarAviso(mensaje);
        }
    });

    connect(paginaRegistroVehiculo, &RegistroVehiculoPage::registrarRequested, this,
            [this, &backend](const RegistroVehiculoForm& formulario) {
        VehiculoDTO datos;
        datos.placa = formulario.placa.toLocal8Bit().toStdString();
        datos.marca = formulario.marca.toLocal8Bit().toStdString();
        datos.modelo = formulario.modelo.toLocal8Bit().toStdString();

        const ResultadoDTO resultado = backend.beneficiarios().registrarVehiculo(
            formulario.identificador.toLocal8Bit().toStdString(), datos);
        const QString mensaje = QString::fromLocal8Bit(resultado.mensaje.c_str());
        if (resultado.exito) {
            const QString identificador = formulario.identificador;
            paginaRegistroVehiculo->limpiar();
            paginaRegistroVehiculo->setIdentificador(identificador);
            mostrarMensaje(mensaje);
        } else {
            paginaRegistroVehiculo->mostrarError(mensaje);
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
