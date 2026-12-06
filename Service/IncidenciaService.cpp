#include "IncidenciaService.h"
#include "ServiceUtil.h"

#include <algorithm>
#include <cctype>

using namespace std;
using util::resultado;
using util::limpiarError;
using util::recortar;

// true si el texto son solo digitos (maximo 9)
static bool idValido(const string& texto) {
    return !texto.empty() && texto.size() <= 9 &&
        all_of(texto.begin(), texto.end(),
               [](unsigned char c) { return isdigit(c) != 0; });
}

// Constructor
IncidenciaService::IncidenciaService(IncidenciaRepository& incidencias)
    : incidencias(incidencias) {
}

// Registrar una incidencia
ResultadoDTO IncidenciaService::registrar(IncidenciaDTO datos) {

    datos.tipoIncidencia = recortar(datos.tipoIncidencia);
    datos.descripcion = recortar(datos.descripcion);
    datos.idRegistro = recortar(datos.idRegistro);
    datos.idOperador = recortar(datos.idOperador);

    if (datos.tipoIncidencia.empty() || datos.tipoIncidencia.size() > 200) {
        return resultado(false, "El tipo de incidencia es obligatorio (maximo 200 caracteres).");
    }
    if (datos.descripcion.size() > 200) {
        return resultado(false, "La descripcion no puede superar 200 caracteres.");
    }
    if (!idValido(datos.idRegistro) || !idValido(datos.idOperador)) {
        return resultado(false, "Los ids de registro y de operador no son validos.");
    }

    int id = 0;
    if (!incidencias.registrar(datos, id)) {
        return resultado(false, limpiarError(incidencias.getUltimoError()));
    }

    return resultado(true, "Incidencia registrada.", to_string(id));
}

// Consultar una incidencia
ResultadoDTO IncidenciaService::consultar(int idIncidencia, IncidenciaDTO& incidencia) {

    if (!incidencias.buscarPorId(idIncidencia, incidencia)) {
        return resultado(false, limpiarError(incidencias.getUltimoError()));
    }

    return resultado(true, "Incidencia encontrada.");
}

// Listar por estado
ResultadoDTO IncidenciaService::listarPorEstado(const string& estado, vector<IncidenciaDTO>& lista) {

    lista = incidencias.listarPorEstado(recortar(estado));

    if (lista.empty() && !incidencias.getUltimoError().empty()) {
        return resultado(false, limpiarError(incidencias.getUltimoError()));
    }

    return resultado(true, "Incidencias encontradas: " + to_string(lista.size()) + ".");
}

// Base de resolver y reabrir
ResultadoDTO IncidenciaService::cambiarEstado(int idIncidencia, const string& nuevoEstado) {

    IncidenciaDTO actual;
    if (!incidencias.buscarPorId(idIncidencia, actual)) {
        return resultado(false, limpiarError(incidencias.getUltimoError()));
    }

    if (actual.estado == nuevoEstado) {
        return resultado(false, nuevoEstado == "Resuelta"
            ? "La incidencia ya esta resuelta."
            : "La incidencia ya esta abierta.");
    }

    if (!incidencias.cambiarEstado(idIncidencia, nuevoEstado)) {
        return resultado(false, limpiarError(incidencias.getUltimoError()));
    }

    return resultado(true, nuevoEstado == "Resuelta"
        ? "Incidencia resuelta."
        : "Incidencia reabierta.");
}

// Marcar como resuelta
ResultadoDTO IncidenciaService::resolver(int idIncidencia) {
    return cambiarEstado(idIncidencia, "Resuelta");
}

// Reabrir
ResultadoDTO IncidenciaService::reabrir(int idIncidencia) {
    return cambiarEstado(idIncidencia, "Abierta");
}