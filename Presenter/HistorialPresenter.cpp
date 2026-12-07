#include "HistorialPresenter.h"

#include "BaseWindow.h"
#include "Controller/Aplicacion.h"
#include "HistorialPage.h"

namespace {

QString aTexto(const std::string& texto) {
    return QString::fromLocal8Bit(texto.c_str());
}

void cargarHistorial(Aplicacion& backend, HistorialPage* pagina,
                     const FiltrosHistorial& filtros) {
    BaseWindow* ventana = BaseWindow::de(pagina);
    std::vector<HistorialDTO> historial;
    const ResultadoDTO resultado = backend.acceso().consultarHistorialPorFiltros(
        filtros.fecha.toString("yyyy-MM-dd").toStdString(),
        filtros.zona.toLocal8Bit().toStdString(),
        filtros.operador.toLocal8Bit().toStdString(),
        filtros.turno.toLocal8Bit().toStdString(),
        historial);

    if (!resultado.exito) {
        if (ventana) ventana->mostrarMensaje(aTexto(resultado.mensaje), true);
        return;
    }

    QVector<AccesoFila> filas;
    filas.reserve(static_cast<int>(historial.size()));
    for (const HistorialDTO& registro : historial) {
        filas.append({aTexto(registro.nombreBeneficiario),
                      aTexto(registro.identificadorInstitucional),
                      aTexto(registro.placa),
                      aTexto(registro.horaEntrada),
                      aTexto(registro.horaSalida),
                      aTexto(registro.fecha)});
    }
    pagina->setRegistros(filas);
}

}

void conectarHistorial(Aplicacion& backend, HistorialPage* pagina) {
    std::vector<std::string> zonas;
    std::vector<std::string> operadores;
    std::vector<std::string> turnos;
    const ResultadoDTO resultado = backend.acceso().consultarOpcionesHistorial(
        zonas, operadores, turnos);

    BaseWindow* ventana = BaseWindow::de(pagina);
    if (!resultado.exito) {
        if (ventana) ventana->mostrarMensaje(aTexto(resultado.mensaje), true);
        return;
    }

    QStringList zonasQt;
    QStringList operadoresQt;
    QStringList turnosQt;
    for (const std::string& zona : zonas) zonasQt.append(aTexto(zona));
    for (const std::string& operador : operadores) operadoresQt.append(aTexto(operador));
    for (const std::string& turno : turnos) turnosQt.append(aTexto(turno));
    pagina->setOpcionesFiltros(zonasQt, operadoresQt, turnosQt);

    QObject::connect(pagina, &HistorialPage::filtrosCambiados, pagina,
                     [&backend, pagina](const FiltrosHistorial& filtros) {
        cargarHistorial(backend, pagina, filtros);
    });
    cargarHistorial(backend, pagina, pagina->filtros());
}
