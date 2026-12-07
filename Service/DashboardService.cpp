#include "DashboardService.h"
#include "ServiceUtil.h"

using namespace std;
using util::resultado;
using util::limpiarError;

// Constructor
DashboardService::DashboardService(RegistroRepository& registros, CajonRepository& cajones, IncidenciaRepository& incidencias)
    : registros(registros), cajones(cajones), incidencias(incidencias) {
}

// Resumen del dia
ResultadoDTO DashboardService::resumen(ResumenDTO& resumen) {

    // Vehiculos dentro y cuantos ya pidieron salir
    vector<RegistroDTO> dentro = registros.obtenerVehiculosDentro();
    if (dentro.empty() && !registros.getUltimoError().empty()) {
        return resultado(false, limpiarError(registros.getUltimoError()));
    }

    int pendientes = 0;
    for (const RegistroDTO& r : dentro) {
        if (r.solicitudSalida == "1") {
            pendientes++;
        }
    }

    // Entradas y salidas de hoy
    int entradas = 0;
    int salidas = 0;
    if (!registros.contarMovimientosHoy(entradas, salidas)) {
        return resultado(false, limpiarError(registros.getUltimoError()));
    }

    // Cajones
    vector<CajonDTO> libres = cajones.listarPorEstado("Libre");
    if (libres.empty() && !cajones.getUltimoError().empty()) {
        return resultado(false, limpiarError(cajones.getUltimoError()));
    }

    vector<CajonDTO> ocupados = cajones.listarPorEstado("Ocupado");
    if (ocupados.empty() && !cajones.getUltimoError().empty()) {
        return resultado(false, limpiarError(cajones.getUltimoError()));
    }

    // Incidencias abiertas
    vector<IncidenciaDTO> abiertas = incidencias.listarPorEstado("Abierta");
    if (abiertas.empty() && !incidencias.getUltimoError().empty()) {
        return resultado(false, limpiarError(incidencias.getUltimoError()));
    }

    resumen.vehiculosDentro = to_string(dentro.size());
    resumen.entradasHoy = to_string(entradas);
    resumen.salidasHoy = to_string(salidas);
    resumen.cajonesLibres = to_string(libres.size());
    resumen.cajonesOcupados = to_string(ocupados.size());
    resumen.solicitudesPendientes = to_string(pendientes);
    resumen.incidenciasActivas = to_string(abiertas.size());

    return resultado(true, "Resumen del dia.");
}

// Ultimos movimientos
ResultadoDTO DashboardService::ultimosMovimientos(int cantidad, vector<MovimientoDTO>& lista) {

    lista = registros.obtenerUltimosMovimientos(cantidad);

    if (lista.empty() && !registros.getUltimoError().empty()) {
        return resultado(false, limpiarError(registros.getUltimoError()));
    }

    return resultado(true, "Movimientos encontrados: " + to_string(lista.size()) + ".");
}