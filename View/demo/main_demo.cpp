// SOLO PARA VER LA INTERFAZ. Los datos son de demostración y no tocan la base de datos.
// Uso: upark_demo            -> beneficiario
//      upark_demo admin      -> administrador
//      upark_demo operador   -> operador
//      upark_demo login [bloqueado|expirada|vacios|longitud|credenciales|simultanea]
#include <QApplication>
#include <QFile>
#include <QTimer>

#include "AdminWindow.h"
#include "AltasBajasPage.h"
#include "BeneficiarioWindow.h"
#include "DashboardPage.h"
#include "IncidenciasPage.h"
#include "LoginWindow.h"
#include "OperadorWindow.h"
#include "RegistrarEntradaPage.h"
#include "RegistrarSalidaPage.h"
#include "VehiculosDentroPage.h"
#include "HistorialPage.h"
#include "VehiculosPage.h"
#include "ZonasPage.h"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    app.setStyle("Fusion");
    QFile qss(":/styles.qss");
    if (qss.open(QIODevice::ReadOnly)) app.setStyleSheet(QString::fromUtf8(qss.readAll()));

    const auto cargarDashboard = [](DashboardPage* d) {
        d->setResumen({315, 378, 63, 281, 315, 5, 3, "10:45 h"});
        d->setMovimientos({{"0315", "UPI-023-A", "Ana Martínez", "Entrada", "09:20 h", "ING-023"},
                           {"0314", "NZX-482-B", "Luis Hernández", "Entrada", "09:12 h", "GRA-041"},
                           {"0063", "ZLP-903-D", "Carlos García", "Salida", "09:10 h", "SOC-018"}});
    };
    if (app.arguments().contains("login")) {
        auto* l = new LoginWindow;
        const QString m = app.arguments().value(app.arguments().indexOf("login") + 1);
        if (m == "bloqueado") l->bloquear("Cuenta bloqueada temporalmente. Intenta nuevamente en 5 minutos");
        else if (m == "expirada") l->mostrarAviso("Tu sesión finalizó tras 15 minutos de inactividad. Inicia sesión nuevamente.", "info");
        else if (m == "credenciales") l->mostrarAviso("Credenciales incorrectas");
        else if (m == "simultanea") l->mostrarAviso("Esta cuenta ya tiene una sesión activa en otro equipo. Cierra esa sesión antes de volver a ingresar.");
        else if (m == "vacios") l->mostrarAviso("Todos los campos son obligatorios");
        else if (m == "longitud") l->mostrarAviso("La contraseña debe tener exactamente 8 caracteres");
        l->show();
    } else if (app.arguments().contains("operador")) {
        auto* w = new OperadorWindow;
        w->setNombreUsuario("Nombre del usuario");
        cargarDashboard(w->dashboard());
        w->registrarEntrada()->setZonas({"Ingeniería", "Graduados", "Sociales", "Pesados"});
        w->registrarEntrada()->setCajonesDisponibles({"ING-025", "ING-026"});
        BeneficiarioInfo b;
        b.encontrado = true; b.nombre = "Daniela Ríos"; b.tipo = "Docente"; b.identificador = "100248";
        b.autorizacion = "Autorización vigente"; b.autorizacionVigente = true;
        b.detalleAutorizacion = "Válida durante el periodo escolar 27-1.";
        b.vehiculos = {{1, "WDX-873-A", "Volkswagen", "Jetta"}, {2, "DSK-582-B", "Toyota", "Corolla"}};
        w->registrarEntrada()->mostrarBeneficiario(b);
        w->vehiculosDentro()->setZonas({"Ingeniería", "Graduados", "Sociales", "Pesados"});
        w->vehiculosDentro()->setEstancias({{"0315", "UPI-023-A", "Ana Martínez", "Ingeniería", "ING-023", "09:20 h", "1 h 25 min", "Dentro"},
                                            {"0314", "NZX-482-B", "Luis Hernández", "Graduados", "GRA-041", "09:12 h", "1 h 33 min", "Dentro"}}, 315, 1);
        w->vehiculosDentro()->setPagina(1, 40);
        EstanciaDetalle e;
        e.encontrada = true; e.folio = "0315"; e.estado = "Dentro"; e.placa = "UPI-023-A"; e.vehiculo = "Volkswagen Jetta · Blanco";
        e.beneficiario = "Ana Martínez"; e.identificador = "100241 · Docente"; e.zonaCajon = "Ingeniería · ING-023";
        e.fechaEntrada = "06 dic 2026"; e.horaEntrada = "09:20 h"; e.transcurrido = "1 h 25 min";
        e.solicitud = "Solicitud de salida"; e.solicitudEstado = "Pendiente";
        e.solicitudNota = "El beneficiario solicitó retirarse.";
        w->registrarSalida()->mostrarEstancia(e);
        w->incidencias()->setTipos({"Obstrucción de cajón"});
        w->incidencias()->setEstados({"Abierta", "Resuelta"});
        w->incidencias()->setEstancias({{"0315", "UPI-023-A", "Ana Martínez"}});
        w->incidencias()->setResumen(3, 2);
        w->incidencias()->setIncidencias({{"Obstrucción de acceso", "Paso bloqueado en acceso norte.", "Ana Martínez", "UPI-023-A", "06/12/2026", "Abierta"},
                                          {"Falla de lector", "Lector de acceso restablecido.", "", "", "06 dic · 08:55 h", "Resuelta"}}, 6);
        const int pag = app.arguments().value(app.arguments().indexOf("operador") + 1).toInt();
        if (pag > 0) w->mostrarPagina(pag);
        w->show();
        const QString modal = app.arguments().value(app.arguments().indexOf("operador") + 2);
        ComprobanteMovimiento c{"0316", "Daniela Ríos", "WDX-873-A", "Ingeniería · ING-025", "06 dic 2026", "10:45 h", "10:45 h", "1 h 25 min"};
        if (modal == "entrada") w->registrarEntrada()->mostrarEntradaRegistrada(c);
        if (modal == "salida") w->registrarSalida()->mostrarSalidaRegistrada(c);
    } else if (app.arguments().contains("admin")) {
        auto* w = new AdminWindow;
        w->setNombreUsuario("Nombre del usuario");
        cargarDashboard(w->dashboard());
        w->historial()->setPeriodo("27-1");
        w->historial()->setRegistros({{"B1", "DEMO-01", "ABC123A", "07:05", "14:10", "23/11/2026"}});
        w->altasBajas()->setPeriodo("27-1");
        w->altasBajas()->setBeneficiarios({{1, "DEMO-01", "Docente de prueba", "demo@ipn.mx", true}});
        QVector<CajonView> cajones;
        for (int i = 0; i < 138; ++i) {
            CajonView c;
            c.idCajon = i + 1;
            c.numero = QString("%1").arg(i + 1, 3, 10, QChar('0'));
            c.seccion = QString(QChar('A' + i / 46));
            c.fila = (i % 46) / 23 + 1;
            c.estado = i % 11 == 5 ? EstadoCajon::Reservado
                     : i % 2 ? EstadoCajon::Ocupado : EstadoCajon::Disponible;
            c.tipo = "Estándar";
            cajones.append(c);
        }
        w->zonas()->setCajones("Ingeniería", cajones);
        const int pag = app.arguments().value(app.arguments().indexOf("admin") + 1).toInt();
        if (pag > 0) w->mostrarPagina(pag);
        w->show();
    } else {
        auto* w = new BeneficiarioWindow;
        w->setNombreUsuario("DEMO Beneficiario");
        w->vehiculos()->setVehiculos({{1, "ABC123A", "Marca demo", "Modelo demo"}});
        w->show();
    }
    // Captura automática para revisar el diseño: UPARK_SHOT=archivo.png UPARK_SIZE=1366x768
    const QString shot = qEnvironmentVariable("UPARK_SHOT");
    if (!shot.isEmpty()) {
        const QStringList wh = qEnvironmentVariable("UPARK_SIZE", "1440x960").split('x');
        for (auto* w : QApplication::topLevelWidgets())
            if (w->isVisible()) w->resize(wh.value(0).toInt(), wh.value(1).toInt());
        QTimer::singleShot(600, [shot] {
            for (auto* w : QApplication::topLevelWidgets())
                if (w->isVisible()) { w->grab().save(shot); break; }
            QApplication::quit();
        });
    }
    return app.exec();
}
