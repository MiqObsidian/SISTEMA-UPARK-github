#include "AccesoService.h"

#include <algorithm>
#include <cctype>

using namespace std;

// Crea un ResultadoDTO
static ResultadoDTO resultado(bool exito, const string& mensaje, const string& dato = "") {
    ResultadoDTO r;
    r.exito = exito;
    r.mensaje = mensaje;
    r.dato = dato;
    return r;
}

// Convierte a mayusculas (para comparar placas sin importar el formato)
static string aMayusculas(string texto) {
    transform(texto.begin(), texto.end(), texto.begin(),
              [](unsigned char c) { return static_cast<char>(toupper(c)); });
    return texto;
}

// Constructor
AccesoService::AccesoService(BeneficiarioRepository& beneficiarios,
                             VehiculoRepository& vehiculos,
                             RegistroRepository& registros)
    : beneficiarios(beneficiarios), vehiculos(vehiculos), registros(registros) {
}

// Quita el prefijo "[SQLSTATE] [Microsoft][ODBC...]" y deja el mensaje final
string AccesoService::limpiarError(const string& error) {
    size_t pos = error.rfind(']');
    string texto = (pos == string::npos) ? error : error.substr(pos + 1);

    size_t inicio = texto.find_first_not_of(" \n\r\t");
    size_t fin = texto.find_last_not_of(" \n\r\t");
    if (inicio == string::npos) {
        return error;
    }
    return texto.substr(inicio, fin - inicio + 1);
}

// Buscar el registro abierto de un beneficiario
bool AccesoService::buscarRegistroAbierto(int idBeneficiario, RegistroDTO& registro, string& error) {

    vector<RegistroDTO> dentro = registros.obtenerVehiculosDentro();

    if (dentro.empty() && !registros.getUltimoError().empty()) {
        error = limpiarError(registros.getUltimoError());
        return false;
    }

    for (const RegistroDTO& r : dentro) {
        if (r.idBeneficiario == to_string(idBeneficiario)) {
            registro = r;
            return true;
        }
    }

    error = "El beneficiario no tiene un vehiculo dentro.";
    return false;
}

// Registrar la entrada
ResultadoDTO AccesoService::registrarEntrada(const string& identificador, const string& placa, int idOperador) {

    if (identificador.empty() || placa.empty()) {
        return resultado(false, "Debe indicar la boleta o numero de empleado y la placa.");
    }

    // 1. Beneficiario existente
    BeneficiarioDTO beneficiario;
    if (!beneficiarios.buscarPorIdentificador(identificador, beneficiario)) {
        return resultado(false, limpiarError(beneficiarios.getUltimoError()));
    }

    // 2. Beneficiario activo
    if (beneficiario.estado != "Activo") {
        return resultado(false, "El beneficiario no esta activo.");
    }

    // 3. Periodo de autorizacion vigente
    int idBeneficiario = stoi(beneficiario.idBeneficiario);
    bool vigente = false;
    if (!beneficiarios.periodoVigente(idBeneficiario, vigente)) {
        return resultado(false, limpiarError(beneficiarios.getUltimoError()));
    }
    if (!vigente) {
        return resultado(false, "El periodo de autorizacion no esta vigente.");
    }

    // 4. La placa debe pertenecer al beneficiario
    vector<VehiculoDTO> lista = vehiculos.obtenerPorBeneficiario(idBeneficiario);
    if (lista.empty() && !vehiculos.getUltimoError().empty()) {
        return resultado(false, limpiarError(vehiculos.getUltimoError()));
    }

    int idVehiculo = 0;
    bool encontrado = false;
    for (const VehiculoDTO& v : lista) {
        if (aMayusculas(v.placa) == aMayusculas(placa)) {
            idVehiculo = stoi(v.idVehiculo);
            encontrado = true;
            break;
        }
    }
    if (!encontrado) {
        return resultado(false, "La placa no esta registrada para este beneficiario.");
    }

    // 5. Registrar (el Repository valida que no haya otro vehiculo dentro
    //    y que el cajon no este deshabilitado; marca el cajon Ocupado)
    int idRegistro = 0;
    if (!registros.registrarEntrada(idVehiculo, idOperador, idRegistro)) {
        return resultado(false, limpiarError(registros.getUltimoError()));
    }

    return resultado(true, "Entrada registrada.", to_string(idRegistro));
}

// Solicitar la salida
ResultadoDTO AccesoService::solicitarSalida(const string& identificador) {

    if (identificador.empty()) {
        return resultado(false, "Debe indicar la boleta o numero de empleado.");
    }

    BeneficiarioDTO beneficiario;
    if (!beneficiarios.buscarPorIdentificador(identificador, beneficiario)) {
        return resultado(false, limpiarError(beneficiarios.getUltimoError()));
    }

    RegistroDTO abierto;
    string error;
    if (!buscarRegistroAbierto(stoi(beneficiario.idBeneficiario), abierto, error)) {
        return resultado(false, error);
    }

    if (abierto.solicitudSalida == "1") {
        return resultado(false, "Ya se envio la solicitud de salida.");
    }

    if (!registros.solicitarSalida(stoi(abierto.idRegistro))) {
        return resultado(false, limpiarError(registros.getUltimoError()));
    }

    return resultado(true, "Solicitud de salida enviada.", abierto.idRegistro);
}

// Confirmar la salida
ResultadoDTO AccesoService::confirmarSalida(const string& identificador) {

    if (identificador.empty()) {
        return resultado(false, "Debe indicar la boleta o numero de empleado.");
    }

    BeneficiarioDTO beneficiario;
    if (!beneficiarios.buscarPorIdentificador(identificador, beneficiario)) {
        return resultado(false, limpiarError(beneficiarios.getUltimoError()));
    }

    RegistroDTO abierto;
    string error;
    if (!buscarRegistroAbierto(stoi(beneficiario.idBeneficiario), abierto, error)) {
        return resultado(false, error);
    }

    if (abierto.solicitudSalida != "1") {
        return resultado(false, "El beneficiario aun no ha solicitado la salida.");
    }

    // El Repository registra la hora y libera el cajon
    if (!registros.registrarSalida(stoi(abierto.idRegistro))) {
        return resultado(false, limpiarError(registros.getUltimoError()));
    }

    return resultado(true, "Salida registrada.", abierto.idRegistro);
}

// Vehiculos que estan dentro ahora
ResultadoDTO AccesoService::consultarVehiculosDentro(vector<RegistroDTO>& lista) {

    lista = registros.obtenerVehiculosDentro();

    if (lista.empty() && !registros.getUltimoError().empty()) {
        return resultado(false, limpiarError(registros.getUltimoError()));
    }

    return resultado(true, "Vehiculos dentro: " + to_string(lista.size()) + ".");
}

// Historial de un beneficiario
ResultadoDTO AccesoService::consultarHistorial(const string& identificador, vector<RegistroDTO>& lista) {

    if (identificador.empty()) {
        return resultado(false, "Debe indicar la boleta o numero de empleado.");
    }

    BeneficiarioDTO beneficiario;
    if (!beneficiarios.buscarPorIdentificador(identificador, beneficiario)) {
        return resultado(false, limpiarError(beneficiarios.getUltimoError()));
    }

    lista = registros.obtenerHistorialPorBeneficiario(stoi(beneficiario.idBeneficiario));

    if (lista.empty() && !registros.getUltimoError().empty()) {
        return resultado(false, limpiarError(registros.getUltimoError()));
    }

    return resultado(true, "Movimientos encontrados: " + to_string(lista.size()) + ".");
}

ResultadoDTO AccesoService::consultarHistorialPorFiltros(
    const string& fecha, const string& zona, const string& operador, const string& turno,
    vector<HistorialDTO>& lista) {
    if (fecha.size() != 10 || fecha[4] != '-' || fecha[7] != '-') {
        return resultado(false, "La fecha del historial debe tener formato AAAA-MM-DD.");
    }

    lista = registros.obtenerHistorial(fecha, zona, operador, turno);
    if (lista.empty() && !registros.getUltimoError().empty()) {
        return resultado(false, limpiarError(registros.getUltimoError()));
    }
    return resultado(true, "Registros encontrados: " + to_string(lista.size()) + ".");
}

ResultadoDTO AccesoService::consultarOpcionesHistorial(
    vector<string>& zonas, vector<string>& operadores, vector<string>& turnos) {
    if (!registros.obtenerOpcionesHistorial(zonas, operadores, turnos)) {
        return resultado(false, limpiarError(registros.getUltimoError()));
    }
    return resultado(true, "Filtros de historial cargados.");
}

ResultadoDTO AccesoService::consultarUltimosMovimientos(vector<MovimientoDTO>& lista) {
    lista = registros.obtenerUltimosMovimientos();
    if (lista.empty() && !registros.getUltimoError().empty()) {
        return resultado(false, limpiarError(registros.getUltimoError()));
    }
    return resultado(true, "Movimientos recientes: " + to_string(lista.size()) + ".");
}

ResultadoDTO AccesoService::consultarConteosDeHoy(int& entradas, int& salidas) {
    if (!registros.obtenerConteosDeHoy(entradas, salidas)) {
        return resultado(false, limpiarError(registros.getUltimoError()));
    }
    return resultado(true, "Resumen diario consultado.");
}