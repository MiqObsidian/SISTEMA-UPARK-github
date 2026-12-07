#include "AuthController.h"
#include "ControllerUtil.h"

#include <algorithm>
#include <cctype>

using namespace std;
using namespace std::chrono;

// Constructor
AuthController::AuthController(AuthService& servicio, Sesion& sesion)
    : servicio(servicio), sesion(sesion) {
}

// Minusculas y sin espacios en los extremos
string AuthController::normalizar(const string& usuario) {
    size_t inicio = usuario.find_first_not_of(" \t\r\n");
    if (inicio == string::npos) {
        return "";
    }
    size_t fin = usuario.find_last_not_of(" \t\r\n");
    string r = usuario.substr(inicio, fin - inicio + 1);
    transform(r.begin(), r.end(), r.begin(),
              [](unsigned char c) { return static_cast<char>(tolower(c)); });
    return r;
}

// Aviso de bloqueo con los minutos que faltan
string AuthController::mensajeBloqueo(int segundos) {
    int minutos = (segundos + 59) / 60;
    if (minutos < 1) {
        minutos = 1;
    }
    return "Cuenta bloqueada temporalmente. Intenta nuevamente en " +
           to_string(minutos) + (minutos == 1 ? " minuto" : " minutos");
}

// Segundos de bloqueo restantes
int AuthController::segundosBloqueo(const string& usuario) const {
    auto it = intentos.find(normalizar(usuario));
    if (it == intentos.end()) {
        return 0;
    }
    auto ms = duration_cast<milliseconds>(it->second.bloqueadoHasta - steady_clock::now()).count();
    return ms > 0 ? static_cast<int>((ms + 999) / 1000) : 0;
}

// Sesion actual
const Sesion& AuthController::sesionActual() const {
    return sesion;
}

// Iniciar sesion
ResultadoDTO AuthController::iniciarSesion(const string& usuario, const string& contrasena) {

    if (sesion.estaActiva()) {
        ResultadoDTO r;
        r.exito = false;
        r.mensaje = "Ya hay una sesion iniciada. Cierrela primero.";
        return r;
    }

    const string clave = normalizar(usuario);

    // Bloqueo vigente: ni siquiera se revisa la contrasena
    int restante = segundosBloqueo(usuario);
    if (restante > 0) {
        ResultadoDTO r;
        r.exito = false;
        r.mensaje = mensajeBloqueo(restante);
        r.dato = "BLOQUEADA";
        return r;
    }

    CuentaDTO cuenta;
    ResultadoDTO r = servicio.iniciarSesion(usuario, contrasena, cuenta);

    if (r.exito) {
        intentos.erase(clave);   // Un acceso correcto reinicia el contador
        sesion.iniciar(cuenta);
        return r;
    }

    // Solo cuentan los intentos con credenciales incorrectas
    if (r.dato == "CREDENCIALES" && !clave.empty()) {
        Intentos& i = intentos[clave];
        i.fallos++;
        if (i.fallos >= MAX_INTENTOS) {
            i.fallos = 0;
            i.bloqueadoHasta = steady_clock::now() + minutes(MINUTOS_BLOQUEO);
            r.mensaje = mensajeBloqueo(MINUTOS_BLOQUEO * 60);
            r.dato = "BLOQUEADA";
        }
    }

    return r;
}

// Cerrar sesion
ResultadoDTO AuthController::cerrarSesion() {

    ResultadoDTO r;

    if (!sesion.estaActiva()) {
        r.exito = false;
        r.mensaje = "No hay una sesion iniciada.";
        return r;
    }

    sesion.cerrar();
    r.exito = true;
    r.mensaje = "Sesion cerrada.";
    return r;
}

// Cambiar la contrasena propia
ResultadoDTO AuthController::cambiarContrasena(const string& contrasenaActual, const string& contrasenaNueva) {

    ResultadoDTO permiso = ctrl::exigirSesion(sesion);
    if (!permiso.exito) {
        return permiso;
    }

    return servicio.cambiarContrasena(sesion.getUsuario(), contrasenaActual, contrasenaNueva);
}

// Restablecer la contrasena de otra cuenta
ResultadoDTO AuthController::restablecerContrasena(int idCuenta, const string& contrasenaNueva) {

    ResultadoDTO permiso = ctrl::exigirAdmin(sesion);
    if (!permiso.exito) {
        return permiso;
    }

    return servicio.establecerContrasena(idCuenta, contrasenaNueva);
}