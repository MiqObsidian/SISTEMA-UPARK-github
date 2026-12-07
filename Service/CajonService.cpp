#include "CajonService.h"
#include "ServiceUtil.h"

#include <cctype>
#include <algorithm>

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

ResultadoDTO CajonService::listarTodos(vector<CajonDTO>& lista) {
    lista = cajones.listarTodos();
    if (lista.empty() && !cajones.getUltimoError().empty())
        return resultado(false, limpiarError(cajones.getUltimoError()));
    return resultado(true, "Cajones encontrados: " + to_string(lista.size()) + ".");
}

ResultadoDTO CajonService::listarZonas(vector<ZonaDTO>& zonas) {
    zonas = cajones.listarZonas();
    if (zonas.empty() && !cajones.getUltimoError().empty())
        return resultado(false, limpiarError(cajones.getUltimoError()));
    return resultado(true, "Zonas encontradas: " + to_string(zonas.size()) + ".");
}

static bool normalizarSeccion(const string& entrada, string& seccion) {
    seccion = recortar(entrada);
    if (seccion.empty() || seccion.size() > 10) return false;
    transform(seccion.begin(), seccion.end(), seccion.begin(), [](unsigned char c) {
        return static_cast<char>(toupper(c));
    });
    return all_of(seccion.begin(), seccion.end(), [](unsigned char c) {
        return (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_' || c == '-';
    });
}

ResultadoDTO CajonService::agregar(const string& zona, const string& seccionEntrada,
                                   int fila, int idAdmin) {
    const string z = recortar(zona);
    string seccion;
    if (z.empty()) return resultado(false, "Debe seleccionar una zona.");
    if (!normalizarSeccion(seccionEntrada, seccion))
        return resultado(false, "La sección debe tener de 1 a 10 caracteres alfanuméricos, guion o guion bajo.");
    if (fila <= 0) return resultado(false, "La fila debe ser mayor que cero.");
    if (idAdmin <= 0) return resultado(false, "La sesión de administrador no es válida.");

    int numero = 0;
    if (!cajones.agregarCajon(z, seccion, fila, idAdmin, numero))
        return resultado(false, limpiarError(cajones.getUltimoError()));

    return resultado(true, "Se agregó el cajón " + to_string(numero) + " en " + z + ".");
}

ResultadoDTO CajonService::cambiarUbicacion(int idCajon, const string& seccionEntrada, int fila) {
    string seccion;
    if (idCajon <= 0) return resultado(false, "Debe seleccionar un cajón válido.");
    if (!normalizarSeccion(seccionEntrada, seccion))
        return resultado(false, "La sección debe tener de 1 a 10 caracteres alfanuméricos, guion o guion bajo.");
    if (fila <= 0) return resultado(false, "La fila debe ser mayor que cero.");

    CajonDTO cajon;
    if (!cajones.buscarPorId(idCajon, cajon))
        return resultado(false, limpiarError(cajones.getUltimoError()));
    if (cajon.estado == "Ocupado")
        return resultado(false, "No se puede cambiar la ubicación de un cajón ocupado.");
    if (cajon.seccion == seccion && cajon.fila == fila)
        return resultado(false, "El cajón ya está en esa sección y fila.");

    bool dentro = false;
    if (!cajones.hayVehiculoDentro(idCajon, dentro))
        return resultado(false, limpiarError(cajones.getUltimoError()));
    if (dentro)
        return resultado(false, "No se puede cambiar la ubicación: hay un vehículo dentro.");

    if (!cajones.cambiarUbicacion(idCajon, seccion, fila))
        return resultado(false, limpiarError(cajones.getUltimoError()));
    return resultado(true, "Se actualizó la ubicación del cajón.");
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