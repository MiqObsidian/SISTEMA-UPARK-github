#include <QApplication>
#include <QEvent>
#include <QFile>
#include <QMessageBox>
#include <QTimer>
#include <memory>
#include <QDebug>

#include "AdminWindow.h"
#include "BeneficiarioWindow.h"
#include "BienvenidaWindow.h"
#include "LoginWindow.h"
#include "OperadorWindow.h"
#include "RegistroBeneficiarioWindow.h"
#include "Controller/Aplicacion.h"
#include "Presenter/AltasBajasPresenter.h"
#include "Presenter/DashboardPresenter.h"
#include "Presenter/HistorialPresenter.h"
#include "Presenter/MapaPresenter.h"

// ---------------------------------------------------------------------------
// Conexión con el backend (AuthController / Aplicacion / Sesion).
// Valida usuario y contraseña y aplica el bloqueo de 3 intentos / 5 min.
// Pendiente en el backend: sesión única entre equipos.
// ---------------------------------------------------------------------------
struct ResultadoLogin {
    bool ok = false;
    QString rol;              // "Administrador" | "Operador"
    QString nombre;           // nombre completo para la barra superior
    QString aviso;            // mensaje a mostrar si ok == false
    bool cuentaBloqueada = false;
    int segundosBloqueo = 0;  // tiempo que falta para desbloquear el login
};

static ResultadoLogin iniciarSesion(Aplicacion& backend, const QString& usuario, const QString& contrasena) {
    ResultadoLogin r;

    // El usuario viaja a la BD (pagina de codigos local); la contrasena solo se
    // convierte en hash, por eso va en UTF-8.
    const ResultadoDTO res = backend.auth().iniciarSesion(
        usuario.toLocal8Bit().toStdString(), contrasena.toUtf8().toStdString());

    if (!res.exito) {
        r.aviso = QString::fromStdString(res.mensaje);
        if (res.dato == "BLOQUEADA") {
            r.cuentaBloqueada = true;
            r.segundosBloqueo = backend.auth().segundosBloqueo(usuario.toLocal8Bit().toStdString());
        }
        return r;
    }

    const Sesion& sesion = backend.auth().sesionActual();
    r.ok = true;
    r.rol = (sesion.getRol() == "Admin") ? "Administrador" : "Operador";
    r.nombre = QString::fromLocal8Bit(sesion.getNombreCompleto().c_str());
    return r;
}

static void cerrarSesionBackend(Aplicacion& backend) {
    backend.auth().cerrarSesion();
}

// Cierra la sesión tras 15 minutos sin actividad del usuario.
class Inactividad : public QObject {
    Q_OBJECT
public:
    explicit Inactividad(QObject* parent = nullptr) : QObject(parent) {
        reloj.setSingleShot(true);
        reloj.setInterval(15 * 60 * 1000);
        connect(&reloj, &QTimer::timeout, this, &Inactividad::expirada);
    }
    void iniciar() { qApp->installEventFilter(this); reloj.start(); }
    void detener() { qApp->removeEventFilter(this); reloj.stop(); }
signals:
    void expirada();
protected:
    bool eventFilter(QObject* o, QEvent* e) override {
        switch (e->type()) {
            case QEvent::MouseButtonPress: case QEvent::MouseMove:
            case QEvent::KeyPress: case QEvent::Wheel:
                if (reloj.isActive()) reloj.start();
                break;
            default: break;
        }
        return QObject::eventFilter(o, e);
    }
private:
    QTimer reloj;
};

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    app.setStyle("Fusion");
    QFile qss(":/styles.qss");
    if (qss.open(QIODevice::ReadOnly)) app.setStyleSheet(QString::fromUtf8(qss.readAll()));

        qDebug() << "styles.qss disponible:" << QFile::exists(":/styles.qss");

    // Vista previa sin backend: SistemaUPark.exe --vista login|admin|operador|beneficiario
    const QStringList args = app.arguments();
    if (args.size() > 2 && args.at(1) == "--vista") {
        std::unique_ptr<QWidget> w;
        const QString v = args.at(2);
        if (v == "bienvenida") w.reset(new BienvenidaWindow);
        else if (v == "registro") w.reset(new RegistroBeneficiarioWindow);
        else if (v == "login") w.reset(new LoginWindow);
        else if (v == "admin") { auto* a = new AdminWindow; a->setNombreUsuario("Administrador (vista)"); w.reset(a); }
        else if (v == "operador") { auto* o = new OperadorWindow; o->setNombreUsuario("Operador (vista)"); w.reset(o); }
        else { auto* b = new BeneficiarioWindow; b->setNombreUsuario("Beneficiario (vista)"); w.reset(b); }
        if (auto* base = qobject_cast<BaseWindow*>(w.get()))
            QObject::connect(base, &BaseWindow::cerrarSesionRequested, &app, &QApplication::quit);
        w->show();
        return app.exec();
    }

    // Flujo real: conexión con la BD → Inicio de sesión → ventana del perfil.
    Aplicacion backend;
    if (!backend.iniciar()) {
        QMessageBox::critical(nullptr, "UPark",
            "No se pudo conectar con la base de datos.\n\n" +
            QString::fromLocal8Bit(backend.getUltimoError().c_str()));
        return 1;
    }

    BienvenidaWindow bienvenida;
    LoginWindow login;
    Inactividad inactividad;
    std::unique_ptr<BaseWindow> principal;
    bool registroSolicitado = false;

    auto volverAlLogin = [&](bool porInactividad) {
        inactividad.detener();
        cerrarSesionBackend(backend);
        if (principal) { principal->hide(); principal.release()->deleteLater(); }
        login.desbloquear();
        login.limpiarCampos();
        login.show();
        if (porInactividad)
            login.mostrarAviso("Tu sesión finalizó tras 15 minutos de inactividad. Inicia sesión nuevamente.", "info");
    };

    QObject::connect(&login, &LoginWindow::solicitarSalidaRequested, &app,
                     [&backend, &login](const QString& identificador) {
        const ResultadoDTO resultado = backend.acceso().solicitarSalida(
            identificador.toLocal8Bit().toStdString());
        login.mostrarAviso(QString::fromLocal8Bit(resultado.mensaje.c_str()),
                           resultado.exito ? "info" : "validacion");
    });

    QObject::connect(&bienvenida, &BienvenidaWindow::iniciarSesionRequested, &app, [&] {
        registroSolicitado = false;
        bienvenida.hide();
        login.limpiarCampos();
        login.show();
    });
    QObject::connect(&bienvenida, &BienvenidaWindow::registrarseRequested, &app, [&] {
        registroSolicitado = true;
        bienvenida.hide();
        login.limpiarCampos();
        login.mostrarAviso("Inicia sesión con una cuenta de administrador para registrar beneficiarios.", "info");
        login.show();
    });

    QObject::connect(&login, &LoginWindow::loginRequested, &app,
                     [&](const QString& usuario, const QString& contrasena) {
        const ResultadoLogin r = iniciarSesion(backend, usuario, contrasena);
        if (!r.ok) {
            if (r.cuentaBloqueada) {
                login.bloquear(r.aviso);
                // Se desbloquea cuando vence el bloqueo del backend
                QTimer::singleShot(qMax(1, r.segundosBloqueo) * 1000, &login, [&login] { login.desbloquear(); });
            }
            else login.mostrarAviso(r.aviso);
            return;
        }
        if (registroSolicitado && r.rol != "Administrador") {
            cerrarSesionBackend(backend);
            registroSolicitado = false;
            login.mostrarAviso("Solo un administrador puede registrar beneficiarios.");
            return;
        }
        if (r.rol == "Administrador") {
            auto* ventana = new AdminWindow;
            ventana->conectarRegistroBeneficiario(backend);
            conectarDashboard(backend, ventana->dashboard());
            conectarHistorial(backend, ventana->historial());
            conectarAltasBajas(backend, ventana, ventana->altasBajas());
            conectarMapa(backend, ventana, ventana->zonas(), true);
            if (registroSolicitado) ventana->mostrarRegistroBeneficiario();
            principal.reset(ventana);
        } else {
            auto* ventana = new OperadorWindow;
            ventana->conectarBackend(backend);
            conectarMapa(backend, ventana, ventana->mapa(), false);
            principal.reset(ventana);
        }
        principal->setNombreUsuario(r.nombre);
        QObject::connect(principal.get(), &BaseWindow::cerrarSesionRequested, &app,
                         [&] { volverAlLogin(false); }, Qt::QueuedConnection);
        login.hide();
        login.limpiarCampos();
        registroSolicitado = false;
        principal->show();
        inactividad.iniciar();
    });
    QObject::connect(&inactividad, &Inactividad::expirada, &app, [&] { volverAlLogin(true); });

    bienvenida.show();
    return app.exec();
}

#include "main.moc"