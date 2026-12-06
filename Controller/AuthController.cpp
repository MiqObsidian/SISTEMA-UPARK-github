#include "AuthController.h"
#include "ControllerUtil.h"

using namespace std;

// Constructor
AuthController::AuthController(AuthService& servicio, Sesion& sesion)
    : servicio(servicio), sesion(sesion) {
}

// Iniciar sesion
ResultadoDTO AuthController::iniciarSesion(const string& usuario, const string& contrasena) {

    if (sesion.estaActiva()) {
        ResultadoDTO r;
        r.exito = false;
        r.mensaje = "Ya hay una sesion iniciada. Cierrela primero.";
        return r;
    }

    CuentaDTO cuenta;
    ResultadoDTO r = servicio.iniciarSesion(usuario, contrasena, cuenta);

    if (r.exito) {
        sesion.iniciar(cuenta);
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