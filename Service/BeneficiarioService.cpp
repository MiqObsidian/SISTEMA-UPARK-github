#include "BeneficiarioService.h"
#include "ServiceUtil.h"
#include "PasswordHasher.h"

#include <cctype>

using namespace std;
using util::resultado;
using util::limpiarError;
using util::contiene;
using util::recortar;

// true si el texto no esta vacio y todos sus caracteres son digitos
static bool soloDigitos(const string& texto) {
    if (texto.empty()) {
        return false;
    }
    for (unsigned char c : texto) {
        if (!isdigit(c)) {
            return false;
        }
    }
    return true;
}

// Valida el formato AAAA-MM-DD (SQL Server valida despues que la fecha exista)
static bool fechaValida(const string& fecha) {
    if (fecha.size() != 10 || fecha[4] != '-' || fecha[7] != '-') {
        return false;
    }
    string anio = fecha.substr(0, 4);
    string mes = fecha.substr(5, 2);
    string dia = fecha.substr(8, 2);
    if (!soloDigitos(anio) || !soloDigitos(mes) || !soloDigitos(dia)) {
        return false;
    }
    int m = stoi(mes);
    int d = stoi(dia);
    return m >= 1 && m <= 12 && d >= 1 && d <= 31;
}

// Quita espacios sobrantes de todos los campos de texto
static void normalizar(BeneficiarioDTO& d) {
    d.idBeneficiario = recortar(d.idBeneficiario);
    d.estado = recortar(d.estado);
    d.correo = recortar(d.correo);
    d.telefono = recortar(d.telefono);
    d.nombre = recortar(d.nombre);
    d.apellido = recortar(d.apellido);
    d.periodoAutorizacion = recortar(d.periodoAutorizacion);
    d.periodoInicio = recortar(d.periodoInicio);
    d.periodoFin = recortar(d.periodoFin);
    d.cajonAsignado = recortar(d.cajonAsignado);
    d.areaEstacionamiento = recortar(d.areaEstacionamiento);
    d.tipoBeneficiario = recortar(d.tipoBeneficiario);
    d.identificadorInstitucional = recortar(d.identificadorInstitucional);
}

// Constructor
BeneficiarioService::BeneficiarioService(BeneficiarioRepository& beneficiarios, RegistroRepository& registros)
    : beneficiarios(beneficiarios), registros(registros) {
}

// Valida los datos personales
string BeneficiarioService::validarPersona(const BeneficiarioDTO& d) {

    if (d.nombre.empty() || d.apellido.empty()) {
        return "El nombre y el apellido son obligatorios.";
    }
    if (d.nombre.size() > 50 || d.apellido.size() > 50) {
        return "El nombre y el apellido no pueden superar 50 caracteres.";
    }
    if (!d.correo.empty() && (d.correo.size() > 50 || d.correo.find('@') == string::npos)) {
        return "El correo no es valido (maximo 50 caracteres).";
    }
    if (!d.telefono.empty() && (d.telefono.size() > 10 || !soloDigitos(d.telefono))) {
        return "El telefono debe tener solo digitos (maximo 10).";
    }
    if (!d.estado.empty() && d.estado != "Activo" && d.estado != "Inactivo") {
        return "El estado debe ser Activo o Inactivo.";
    }
    return "";
}

// Valida el periodo de autorizacion
string BeneficiarioService::validarPeriodo(const string& periodo, const string& inicio, const string& fin) {

    if (periodo.empty() || periodo.size() > 15) {
        return "El periodo es obligatorio (maximo 15 caracteres).";
    }
    if (!fechaValida(inicio) || !fechaValida(fin)) {
        return "Las fechas del periodo deben tener el formato AAAA-MM-DD.";
    }
    if (inicio > fin) {   // El formato AAAA-MM-DD se compara bien como texto
        return "La fecha de inicio no puede ser posterior a la de fin.";
    }
    return "";
}

// Alta de un beneficiario
ResultadoDTO BeneficiarioService::registrar(BeneficiarioDTO datos) {
    return registrarInterno(datos, "", false);
}

ResultadoDTO BeneficiarioService::registrar(BeneficiarioDTO datos, const string& contrasena) {
    return registrarInterno(datos, contrasena, true);
}

ResultadoDTO BeneficiarioService::registrarInterno(BeneficiarioDTO datos, const string& contrasena,
                                                    bool requiereContrasena) {
    normalizar(datos);

    string error = validarPersona(datos);
    const bool tienePeriodo = !datos.periodoAutorizacion.empty() ||
                              !datos.periodoInicio.empty() || !datos.periodoFin.empty();
    if (error.empty() && tienePeriodo) {
        error = validarPeriodo(datos.periodoAutorizacion, datos.periodoInicio, datos.periodoFin);
    }
    if (!error.empty()) {
        return resultado(false, error);
    }

    if (datos.tipoBeneficiario != "Estudiante" && datos.tipoBeneficiario != "Docente") {
        return resultado(false, "El tipo de beneficiario debe ser Estudiante o Docente.");
    }
    if (datos.identificadorInstitucional.empty() || datos.identificadorInstitucional.size() > 20) {
        return resultado(false, "La boleta o numero de empleado es obligatorio (maximo 20 caracteres).");
    }
    const bool tieneCajon = !datos.cajonAsignado.empty() || !datos.areaEstacionamiento.empty();
    if (tieneCajon && (!soloDigitos(datos.cajonAsignado) || datos.cajonAsignado.size() > 9)) {
        return resultado(false, "El numero de cajon no es valido.");
    }
    if (tieneCajon && datos.areaEstacionamiento.empty()) {
        return resultado(false, "La zona del cajon es obligatoria.");
    }
    if (requiereContrasena && contrasena.size() != 8) {
        return resultado(false, "La contrasena debe tener exactamente 8 caracteres.");
    }

    string hashContrasena;
    if (requiereContrasena) {
        hashContrasena = PasswordHasher::hashear(contrasena);
        if (hashContrasena.empty()) {
            return resultado(false, "No se pudo generar el hash de la contrasena.");
        }
    }

    // Que no exista ya un beneficiario con ese identificador
    BeneficiarioDTO existente;
    if (beneficiarios.buscarPorIdentificador(datos.identificadorInstitucional, existente)) {
        return resultado(false, "Ya existe un beneficiario con ese identificador.");
    }
    if (beneficiarios.getUltimoError().rfind("No se encontro", 0) != 0) {
        return resultado(false, limpiarError(beneficiarios.getUltimoError()));
    }

    int id = 0;
    if (!beneficiarios.insertar(datos, datos.identificadorInstitucional, hashContrasena, id)) {
        // El índice filtrado reserva los cajones asignados sin limitar perfiles pendientes.
        if (contiene(beneficiarios.getUltimoError(), "duplicate key")) {
            return resultado(false, "El cajon indicado ya esta asignado a otro beneficiario.");
        }
        return resultado(false, limpiarError(beneficiarios.getUltimoError()));
    }

    return resultado(true, "Beneficiario registrado.", to_string(id));
}

// Actualizar datos personales
ResultadoDTO BeneficiarioService::actualizar(BeneficiarioDTO datos) {

    normalizar(datos);

    if (!soloDigitos(datos.idBeneficiario) || datos.idBeneficiario.size() > 9) {
        return resultado(false, "El id del beneficiario no es valido.");
    }

    // "estado" es obligatorio: si llegara vacio, el Repository lo dejaria en Activo
    // y reactivaria por accidente a un beneficiario dado de baja.
    if (datos.estado.empty()) {
        return resultado(false, "El estado es obligatorio.");
    }

    string error = validarPersona(datos);
    if (!error.empty()) {
        return resultado(false, error);
    }
    if (datos.periodoAutorizacion.empty() || datos.periodoAutorizacion.size() > 15) {
        return resultado(false, "El periodo es obligatorio (maximo 15 caracteres).");
    }

    if (!beneficiarios.actualizar(datos)) {
        return resultado(false, limpiarError(beneficiarios.getUltimoError()));
    }

    return resultado(true, "Beneficiario actualizado.");
}

// Renovar el periodo
ResultadoDTO BeneficiarioService::renovarPeriodo(const string& identificador, const string& periodo,
                                                 const string& inicio, const string& fin) {

    string ident = recortar(identificador);
    string per = recortar(periodo);
    string ini = recortar(inicio);
    string fi = recortar(fin);

    if (ident.empty()) {
        return resultado(false, "Debe indicar la boleta o numero de empleado.");
    }

    string error = validarPeriodo(per, ini, fi);
    if (!error.empty()) {
        return resultado(false, error);
    }

    BeneficiarioDTO b;
    if (!beneficiarios.buscarPorIdentificador(ident, b)) {
        return resultado(false, limpiarError(beneficiarios.getUltimoError()));
    }

    if (!beneficiarios.renovarPeriodo(stoi(b.idBeneficiario), per, ini, fi)) {
        return resultado(false, limpiarError(beneficiarios.getUltimoError()));
    }

    return resultado(true, "Periodo actualizado.");
}

// Base de baja y reactivacion
ResultadoDTO BeneficiarioService::cambiarEstado(const string& identificador, const string& nuevoEstado) {

    string ident = recortar(identificador);
    if (ident.empty()) {
        return resultado(false, "Debe indicar la boleta o numero de empleado.");
    }

    BeneficiarioDTO b;
    if (!beneficiarios.buscarPorIdentificador(ident, b)) {
        return resultado(false, limpiarError(beneficiarios.getUltimoError()));
    }

    if (b.estado == nuevoEstado) {
        return resultado(false, nuevoEstado == "Inactivo"
            ? "El beneficiario ya esta dado de baja."
            : "El beneficiario ya esta activo.");
    }

    // No se da de baja a quien tiene un vehiculo dentro
    if (nuevoEstado == "Inactivo") {
        vector<RegistroDTO> dentro = registros.obtenerVehiculosDentro();
        if (dentro.empty() && !registros.getUltimoError().empty()) {
            return resultado(false, limpiarError(registros.getUltimoError()));
        }
        for (const RegistroDTO& r : dentro) {
            if (r.idBeneficiario == b.idBeneficiario) {
                return resultado(false, "No se puede dar de baja: el beneficiario tiene un vehiculo dentro.");
            }
        }
    }

    if (!beneficiarios.cambiarEstado(stoi(b.idBeneficiario), nuevoEstado)) {
        return resultado(false, limpiarError(beneficiarios.getUltimoError()));
    }

    return resultado(true, nuevoEstado == "Inactivo"
        ? "Beneficiario dado de baja."
        : "Beneficiario reactivado.");
}

// Dar de baja (el cajon sigue asignado)
ResultadoDTO BeneficiarioService::darDeBaja(const string& identificador) {
    return cambiarEstado(identificador, "Inactivo");
}

// Reactivar
ResultadoDTO BeneficiarioService::reactivar(const string& identificador) {
    return cambiarEstado(identificador, "Activo");
}

// Consultar un beneficiario
ResultadoDTO BeneficiarioService::consultar(const string& identificador, BeneficiarioDTO& beneficiario) {

    string ident = recortar(identificador);
    if (ident.empty()) {
        return resultado(false, "Debe indicar la boleta o numero de empleado.");
    }

    if (!beneficiarios.buscarPorIdentificador(ident, beneficiario)) {
        return resultado(false, limpiarError(beneficiarios.getUltimoError()));
    }

    return resultado(true, "Beneficiario encontrado.");
}

ResultadoDTO BeneficiarioService::periodoVigente(const string& identificador, bool& vigente) {
    string ident = recortar(identificador);
    if (ident.empty()) {
        return resultado(false, "Debe indicar la boleta o numero de empleado.");
    }

    BeneficiarioDTO beneficiario;
    if (!beneficiarios.buscarPorIdentificador(ident, beneficiario)) {
        return resultado(false, limpiarError(beneficiarios.getUltimoError()));
    }

    int idBeneficiario = 0;
    try {
        idBeneficiario = stoi(beneficiario.idBeneficiario);
    } catch (const exception&) {
        return resultado(false, "El id del beneficiario no es valido.");
    }

    if (!beneficiarios.periodoVigente(idBeneficiario, vigente)) {
        return resultado(false, limpiarError(beneficiarios.getUltimoError()));
    }
    return resultado(true, vigente ? "Autorizacion vigente." : "El periodo de autorizacion no esta vigente.");
}

// Listar todos los beneficiarios
ResultadoDTO BeneficiarioService::listar(vector<BeneficiarioDTO>& lista) {

    lista = beneficiarios.obtenerTodos();

    if (lista.empty() && !beneficiarios.getUltimoError().empty()) {
        return resultado(false, limpiarError(beneficiarios.getUltimoError()));
    }

    return resultado(true, "Beneficiarios encontrados: " + to_string(lista.size()) + ".");
}

// Cambiar el cajon asignado a un beneficiario
ResultadoDTO BeneficiarioService::cambiarCajon(const string& identificador, int numCajon, const string& zona) {

    string ident = recortar(identificador);
    string z = recortar(zona);

    if (ident.empty()) {
        return resultado(false, "Debe indicar la boleta o numero de empleado.");
    }
    if (numCajon <= 0 || z.empty()) {
        return resultado(false, "Debe indicar el numero de cajon y la zona.");
    }

    BeneficiarioDTO b;
    if (!beneficiarios.buscarPorIdentificador(ident, b)) {
        return resultado(false, limpiarError(beneficiarios.getUltimoError()));
    }

    if (!beneficiarios.cambiarCajon(stoi(b.idBeneficiario), numCajon, z)) {
        return resultado(false, limpiarError(beneficiarios.getUltimoError()));
    }

    return resultado(true, "Cajon actualizado.");
}