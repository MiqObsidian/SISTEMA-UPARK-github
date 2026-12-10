#include "VehiculoService.h"
#include "ServiceUtil.h"

#include <algorithm>
#include <cctype>

using namespace std;
using util::resultado;
using util::limpiarError;
using util::contiene;
using util::recortar;

// La placa debe tener entre 5 y 7 letras o numeros
static bool placaValida(const string& placa) {
    if (placa.size() < 5 || placa.size() > 7) {
        return false;
    }
    for (unsigned char c : placa) {
        if (!isalnum(c)) {
            return false;
        }
    }
    return true;
}

// Normaliza y valida los datos de un vehiculo. Devuelve "" si estan bien.
static string normalizarYValidar(VehiculoDTO& datos) {

    datos.placa = recortar(datos.placa);
    transform(datos.placa.begin(), datos.placa.end(), datos.placa.begin(),
              [](unsigned char c) { return static_cast<char>(toupper(c)); });
    datos.marca = recortar(datos.marca);
    datos.modelo = recortar(datos.modelo);
    datos.color = recortar(datos.color);
    datos.tipo = recortar(datos.tipo);

    if (!placaValida(datos.placa)) {
        return "La placa debe tener entre 5 y 7 letras o numeros.";
    }
    if (datos.marca.empty() || datos.modelo.empty() || datos.color.empty() || datos.tipo.empty() ||
        datos.marca.size() > 20 || datos.modelo.size() > 20 ||
        datos.color.size() > 20 || datos.tipo.size() > 20) {
        return "Marca, modelo, color y tipo son obligatorios (maximo 20 caracteres).";
    }
    return "";
}

// Constructor
VehiculoService::VehiculoService(BeneficiarioRepository& beneficiarios, VehiculoRepository& vehiculos)
    : beneficiarios(beneficiarios), vehiculos(vehiculos) {
}

// Registrar un vehiculo
ResultadoDTO VehiculoService::registrar(const string& identificador, VehiculoDTO datos) {

    string ident = recortar(identificador);
    if (ident.empty()) {
        return resultado(false, "Debe indicar la boleta o numero de empleado.");
    }

    // Normalizar
    datos.placa = recortar(datos.placa);
    transform(datos.placa.begin(), datos.placa.end(), datos.placa.begin(),
              [](unsigned char c) { return static_cast<char>(toupper(c)); });
    datos.marca = recortar(datos.marca);
    datos.modelo = recortar(datos.modelo);
    datos.color = recortar(datos.color);
    datos.tipo = recortar(datos.tipo);

    // Validar
    if (!placaValida(datos.placa)) {
        return resultado(false, "La placa debe tener entre 5 y 7 letras o numeros.");
    }
    if (datos.marca.empty() || datos.modelo.empty() || datos.color.empty() || datos.tipo.empty() ||
        datos.marca.size() > 20 || datos.modelo.size() > 20 ||
        datos.color.size() > 20 || datos.tipo.size() > 20) {
        return resultado(false, "Marca, modelo, color y tipo son obligatorios (maximo 20 caracteres).");
    }

    // Beneficiario existente y activo
    BeneficiarioDTO b;
    if (!beneficiarios.buscarPorIdentificador(ident, b)) {
        return resultado(false, limpiarError(beneficiarios.getUltimoError()));
    }
    if (b.estado != "Activo") {
        return resultado(false, "El beneficiario no esta activo.");
    }

    datos.idBeneficiario = b.idBeneficiario;

    // El Repository valida el limite de 3 vehiculos
    int id = 0;
    if (!vehiculos.insertar(datos, id)) {
        // El unico UNIQUE de Vehiculo es la placa
        if (contiene(vehiculos.getUltimoError(), "duplicate key")) {
            return resultado(false, "Ya existe un vehiculo registrado con esa placa.");
        }
        return resultado(false, limpiarError(vehiculos.getUltimoError()));
    }

    return resultado(true, "Vehiculo registrado.", to_string(id));
}

// Consultar los vehiculos de un beneficiario
ResultadoDTO VehiculoService::consultar(const string& identificador, vector<VehiculoDTO>& lista) {

    string ident = recortar(identificador);
    if (ident.empty()) {
        return resultado(false, "Debe indicar la boleta o numero de empleado.");
    }

    BeneficiarioDTO b;
    if (!beneficiarios.buscarPorIdentificador(ident, b)) {
        return resultado(false, limpiarError(beneficiarios.getUltimoError()));
    }

    lista = vehiculos.obtenerPorBeneficiario(stoi(b.idBeneficiario));

    if (lista.empty() && !vehiculos.getUltimoError().empty()) {
        return resultado(false, limpiarError(vehiculos.getUltimoError()));
    }

    return resultado(true, "Vehiculos encontrados: " + to_string(lista.size()) + ".");
}

// Modificar un vehiculo
ResultadoDTO VehiculoService::actualizar(const string& identificador, VehiculoDTO datos) {

    string ident = recortar(identificador);
    if (ident.empty()) {
        return resultado(false, "Debe indicar la boleta o numero de empleado.");
    }

    datos.idVehiculo = recortar(datos.idVehiculo);
    bool idNumerico = !datos.idVehiculo.empty() && datos.idVehiculo.size() <= 9 &&
        all_of(datos.idVehiculo.begin(), datos.idVehiculo.end(),
               [](unsigned char c) { return isdigit(c) != 0; });
    if (!idNumerico) {
        return resultado(false, "El id del vehiculo no es valido.");
    }

    string error = normalizarYValidar(datos);
    if (!error.empty()) {
        return resultado(false, error);
    }

    BeneficiarioDTO b;
    if (!beneficiarios.buscarPorIdentificador(ident, b)) {
        return resultado(false, limpiarError(beneficiarios.getUltimoError()));
    }
    if (b.estado != "Activo") {
        return resultado(false, "El beneficiario no esta activo.");
    }

    datos.idBeneficiario = b.idBeneficiario;

    // El Repository valida que el vehiculo sea del beneficiario y que no este dentro
    if (!vehiculos.actualizar(datos)) {
        if (contiene(vehiculos.getUltimoError(), "duplicate key")) {
            return resultado(false, "Ya existe un vehiculo registrado con esa placa.");
        }
        return resultado(false, limpiarError(vehiculos.getUltimoError()));
    }

    return resultado(true, "Vehiculo actualizado.", datos.idVehiculo);
}