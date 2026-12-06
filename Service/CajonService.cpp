#include "CajonService.h"
#include "ServiceUtil.h"

using namespace std;
using util::resultado;
using util::limpiarError;
using util::recortar;

// Constructor
CajonService::CajonService(CajonRepository& cajones)
    : cajones(cajones) {
}

// Consultar un cajon
ResultadoDTO CajonService::consultar(int numCajon, const string& zona, CajonDTO& cajon) {

    string z = recortar(zona);
    if (numCajon <= 0 || z.empty()) {
        return resultado(false, "Debe indicar el numero de cajon y la zona.");
    }

    if (!cajones.buscarPorNumeroYZona(numCajon, z, cajon)) {
        return resultado(false, limpiarError(cajones.getUltimoError()));
    }

    return resultado(true, "Cajon encontrado.");
}

// Listar por estado
ResultadoDTO CajonService::listarPorEstado(const string& estado, vector<CajonDTO>& lista) {

    lista = cajones.listarPorEstado(recortar(estado));

    if (lista.empty() && !cajones.getUltimoError().empty()) {
        return resultado(false, limpiarError(cajones.getUltimoError()));
    }

    return resultado(true, "Cajones encontrados: " + to_string(lista.size()) + ".");
}

// Deshabilitar o habilitar un cajon
ResultadoDTO CajonService::cambiarEstado(int numCajon, const string& zona, const string& nuevoEstado) {

    string z = recortar(zona);
    string nuevo = recortar(nuevoEstado);

    if (numCajon <= 0 || z.empty()) {
        return resultado(false, "Debe indicar el numero de cajon y la zona.");
    }

    // "Ocupado" lo asigna solo el registro de entrada
    if (nuevo == "Ocupado") {
        return resultado(false, "El estado Ocupado solo lo asigna el registro de entrada.");
    }
    if (nuevo != "Libre" && nuevo != "Deshabilitado") {
        return resultado(false, "Estado no valido. Use Libre o Deshabilitado.");
    }

    CajonDTO c;
    if (!cajones.buscarPorNumeroYZona(numCajon, z, c)) {
        return resultado(false, limpiarError(cajones.getUltimoError()));
    }

    if (c.estado == nuevo) {
        return resultado(false, "El cajon ya esta en ese estado.");
    }

    int idCajon = stoi(c.idCajon);

    // No se libera un cajon mientras su vehiculo siga dentro
    if (nuevo == "Libre") {
        bool dentro = false;
        if (!cajones.hayVehiculoDentro(idCajon, dentro)) {
            return resultado(false, limpiarError(cajones.getUltimoError()));
        }
        if (dentro) {
            return resultado(false, "No se puede liberar: hay un vehiculo dentro.");
        }
    }

    if (!cajones.cambiarEstado(idCajon, nuevo)) {
        return resultado(false, limpiarError(cajones.getUltimoError()));
    }

    return resultado(true, "Estado del cajon actualizado.");
}

// Cantidad de cajones por estado
ResultadoDTO CajonService::resumen(int& libres, int& ocupados, int& deshabilitados) {

    vector<CajonDTO> lista = cajones.listarPorEstado("Libre");
    if (lista.empty() && !cajones.getUltimoError().empty()) {
        return resultado(false, limpiarError(cajones.getUltimoError()));
    }
    libres = static_cast<int>(lista.size());

    lista = cajones.listarPorEstado("Ocupado");
    if (lista.empty() && !cajones.getUltimoError().empty()) {
        return resultado(false, limpiarError(cajones.getUltimoError()));
    }
    ocupados = static_cast<int>(lista.size());

    lista = cajones.listarPorEstado("Deshabilitado");
    if (lista.empty() && !cajones.getUltimoError().empty()) {
        return resultado(false, limpiarError(cajones.getUltimoError()));
    }
    deshabilitados = static_cast<int>(lista.size());

    return resultado(true, "Resumen de cajones.");
}