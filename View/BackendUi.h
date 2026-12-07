#pragma once

#include "DashboardPage.h"
#include "BaseWindow.h"
#include "../Controller/Aplicacion.h"

#include <QDate>
#include <QDateTime>
#include <QTime>

#include <vector>

namespace ui_backend {

inline QString texto(const std::string& value) {
    return QString::fromLocal8Bit(value.c_str());
}

inline bool actualizarDashboard(Aplicacion& backend, DashboardPage* dashboard, BaseWindow* ventana) {
    std::vector<MovimientoDTO> movimientos;
    std::vector<RegistroDTO> dentro;
    std::vector<IncidenciaDTO> incidencias;
    int libres = 0, ocupados = 0, deshabilitados = 0;
    int entradasHoy = 0, salidasHoy = 0;

    ResultadoDTO resultado = backend.acceso().consultarUltimosMovimientos(movimientos);
    if (!resultado.exito) {
        ventana->mostrarMensaje(texto(resultado.mensaje), true);
        return false;
    }
    resultado = backend.acceso().consultarVehiculosDentro(dentro);
    if (!resultado.exito) {
        ventana->mostrarMensaje(texto(resultado.mensaje), true);
        return false;
    }
    resultado = backend.acceso().consultarConteosDeHoy(entradasHoy, salidasHoy);
    if (!resultado.exito) {
        ventana->mostrarMensaje(texto(resultado.mensaje), true);
        return false;
    }
    resultado = backend.cajones().resumen(libres, ocupados, deshabilitados);
    if (!resultado.exito) {
        ventana->mostrarMensaje(texto(resultado.mensaje), true);
        return false;
    }
    resultado = backend.incidencias().listarPorEstado("Abierta", incidencias);
    if (!resultado.exito) {
        ventana->mostrarMensaje(texto(resultado.mensaje), true);
        return false;
    }

    DashboardResumen resumen;
    resumen.vehiculosDentro = static_cast<int>(dentro.size());
    resumen.entradasHoy = entradasHoy;
    resumen.salidasHoy = salidasHoy;
    resumen.cajonesDisponibles = libres;
    resumen.cajonesOcupados = ocupados;
    resumen.incidenciasActivas = static_cast<int>(incidencias.size());
    resumen.actualizacion = QTime::currentTime().toString("HH:mm 'h'");
    dashboard->setResumen(resumen);

    QVector<MovimientoFila> filas;
    filas.reserve(static_cast<int>(movimientos.size()));
    for (const MovimientoDTO& movimiento : movimientos) {
        const QDateTime fecha = QDateTime::fromString(texto(movimiento.fechaHora), "yyyy-MM-dd HH:mm:ss");
        filas.append({texto(movimiento.idRegistro), texto(movimiento.placa),
                      texto(movimiento.nombreBeneficiario), texto(movimiento.tipoMovimiento),
                      fecha.isValid() ? fecha.toString("HH:mm 'h'") : texto(movimiento.fechaHora),
                      texto(movimiento.numCajon)});
    }
    dashboard->setMovimientos(filas);
    return true;
}

inline QString fechaCorta(const QString& fechaHora) {
    const QDate date = QDate::fromString(fechaHora.left(10), "yyyy-MM-dd");
    return date.isValid() ? date.toString("dd/MM/yyyy") : fechaHora.left(10);
}

inline QString horaCorta(const QString& fechaHora) {
    return fechaHora.size() >= 16 ? fechaHora.mid(11, 5) : QString();
}

}
