#include "AuthService.h"
#include "PasswordHasher.h"

using namespace std;

static const size_t LONGITUD_MINIMA = 8;
static const string MENSAJE_CREDENCIALES = "Usuario o contrasena incorrectos.";

// Crea un ResultadoDTO
static ResultadoDTO resultado(bool exito, const string& mensaje, const string& dato = "") {
    ResultadoDTO r;
    r.exito = exito;
    r.mensaje = mensaje;
    r.dato = dato;
    return r;
}

// Constructor
AuthService::AuthService(CuentaRepository& cuentas)
    : cuentas(cuentas) {
}

// Quita el prefijo "[SQLSTATE] [Microsoft][ODBC...]" y deja el mensaje final
string AuthService::limpiarError(const string& error) {
    size_t pos = error.rfind(']');
    string texto = (pos == string::npos) ? error : error.substr(pos + 1);

    size_t inicio = texto.find_first_not_of(" \n\r\t");
    size_t fin = texto.find_last_not_of(" \n\r\t");
    if (inicio == string::npos) {
        return error;
    }
    return texto.substr(inicio, fin - inicio + 1);
}

// Iniciar sesion
ResultadoDTO AuthService::iniciarSesion(const string& usuario, const string& contrasena, CuentaDTO& cuenta) {

    if (usuario.empty() || contrasena.empty()) {
        return resultado(false, "Debe indicar usuario y contrasena.");
    }

    CuentaDTO encontrada;
    if (!cuentas.buscarPorUsuario(usuario, encontrada)) {
        // Usuario inexistente: mismo mensaje que contrasena incorrecta,
        // para no revelar que usuarios existen.
        if (cuentas.getUltimoError().rfind("No existe una cuenta", 0) == 0) {
            return resultado(false, MENSAJE_CREDENCIALES, "CREDENCIALES");
        }
        return resultado(false, limpiarError(cuentas.getUltimoError()));
    }

    if (!PasswordHasher::verificar(contrasena, encontrada.contrasenaHash)) {
        return resultado(false, MENSAJE_CREDENCIALES, "CREDENCIALES");
    }

    // El estado se revisa despues de la contrasena: no se revela el estado
    // de una cuenta a quien no conoce su contrasena.
    if (encontrada.estado != "Activo") {
        return resultado(false, "La cuenta no esta activa.");
    }

    encontrada.contrasenaHash.clear();   // El hash nunca sale del Service
    cuenta = encontrada;

    return resultado(true, "Inicio de sesion correcto.", encontrada.rol);
}

// Establecer una contrasena
ResultadoDTO AuthService::establecerContrasena(int idCuenta, const string& contrasenaNueva) {

    if (contrasenaNueva.size() < LONGITUD_MINIMA) {
        return resultado(false, "La contrasena debe tener al menos 8 caracteres.");
    }

    string hash = PasswordHasher::hashear(contrasenaNueva);
    if (hash.empty()) {
        return resultado(false, "No se pudo generar el hash de la contrasena.");
    }

    if (!cuentas.actualizarContrasenaHash(idCuenta, hash)) {
        return resultado(false, limpiarError(cuentas.getUltimoError()));
    }

    return resultado(true, "Contrasena actualizada.");
}

// Cambiar la contrasena (requiere la actual)
ResultadoDTO AuthService::cambiarContrasena(const string& usuario, const string& contrasenaActual, const string& contrasenaNueva) {

    CuentaDTO cuenta;
    if (!cuentas.buscarPorUsuario(usuario, cuenta) ||
        !PasswordHasher::verificar(contrasenaActual, cuenta.contrasenaHash)) {
        return resultado(false, MENSAJE_CREDENCIALES);
    }

    return establecerContrasena(stoi(cuenta.idCuenta), contrasenaNueva);
}