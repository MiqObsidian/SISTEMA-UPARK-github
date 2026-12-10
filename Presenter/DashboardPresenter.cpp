#include "DashboardPresenter.h"

#include <QDate>
#include <QTime>
#include <QTimer>
#include <vector>

#include "BaseWindow.h"
#include "DashboardPage.h"
#include "Controller/Aplicacion.h"

namespace {

// Texto de la BD (pagina de codigos local) a QString
QString aTexto(const std::string& texto) {
    return QString::fromLocal8Bit(texto.c_str());
}

// "AAAA-MM-DD HH:MM:SS" -> "HH:MM h" si es de hoy, o "DD/MM HH:MM h" si es de otro dia
QString horaMovimiento(const std::string& fechaHora) {
    const QString texto = QString::fromStdString(fechaHora);
    const QString hora = texto.mid(11, 5);
    if (texto.left(10) == QDate::currentDate().toString("yyyy-MM-dd")) {
        return hora + " h";
    }
    return texto.mid(8, 2) + "/" + texto.mid(5, 2) + " " + hora + " h";
}

void actualizarDashboard(Aplicacion& backend, DashboardPage* pagina) {
    BaseWindow* ventana = BaseWindow::de(pagina);

    ResumenDTO resumen;
    const ResultadoDTO resultadoResumen = backend.dashboard().resumen(resumen);
    if (resultadoResumen.exito) {
        DashboardResumen r;
        r.vehiculosDentro = QString::fromStdString(resumen.vehiculosDentro).toInt();
        r.entradasHoy = QString::fromStdString(resumen.entradasHoy).toInt();
        r.salidasHoy = QString::fromStdString(resumen.salidasHoy).toInt();
        r.cajonesDisponibles = QString::fromStdString(resumen.cajonesLibres).toInt();
        r.cajonesOcupados = QString::fromStdString(resumen.cajonesOcupados).toInt();
        r.solicitudesPendientes = QString::fromStdString(resumen.solicitudesPendientes).toInt();
        r.incidenciasActivas = QString::fromStdString(resumen.incidenciasActivas).toInt();
        r.actualizacion = QTime::currentTime().toString("HH:mm") + " h";
        pagina->setResumen(r);
    } else if (ventana) {
        ventana->mostrarMensaje(aTexto(resultadoResumen.mensaje), true);
    }

    std::vector<MovimientoDTO> movimientos;
    const ResultadoDTO resultadoMovimientos = backend.dashboard().ultimosMovimientos(10, movimientos);
    if (resultadoMovimientos.exito) {
        QVector<MovimientoFila> filas;
        for (const MovimientoDTO& m : movimientos) {
            MovimientoFila f;
            f.folio = QString::fromStdString(m.idRegistro).rightJustified(4, '0');
            f.placa = aTexto(m.placa);
            f.beneficiario = aTexto(m.nombreBeneficiario);
            f.movimiento = aTexto(m.tipoMovimiento);
            f.hora = horaMovimiento(m.fechaHora);
            f.cajon = aTexto(m.numCajon);
            filas.append(f);
        }
        pagina->setMovimientos(filas);
    } else if (ventana) {
        ventana->mostrarMensaje(aTexto(resultadoMovimientos.mensaje), true);
    }
}

}  // namespace

void conectarDashboard(Aplicacion& backend, DashboardPage* pagina) {
    actualizarDashboard(backend, pagina);

    // El temporizador es hijo de la pagina: se elimina junto con ella al cerrar sesion
    auto* reloj = new QTimer(pagina);
    QObject::connect(reloj, &QTimer::timeout, pagina,
                     [&backend, pagina] { actualizarDashboard(backend, pagina); });
    reloj->start(30000);
}