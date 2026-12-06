#ifndef AUTH_CONTROLLER_H
#define AUTH_CONTROLLER_H

#include <string>

#include "Sesion.h"
#include "../DTO/ResultadoDTO.h"
#include "../Service/AuthService.h"

using std::string;

class AuthController {
private:
    AuthService& servicio;
    Sesion& sesion;

public:
    // Constructor
    AuthController(AuthService& servicio, Sesion& sesion);

    // Iniciar sesion (en "dato" devuelve el rol: Admin u Operador)
    ResultadoDTO iniciarSesion(const string& usuario, const string& contrasena);

    // Cerrar la sesion actual
    ResultadoDTO cerrarSesion();

    // Cambiar la contrasena de la sesion actual
    ResultadoDTO cambiarContrasena(const string& contrasenaActual, const string& contrasenaNueva);

    // Restablecer la contrasena de una cuenta (solo Admin)
    ResultadoDTO restablecerContrasena(int idCuenta, const string& contrasenaNueva);
};

#endif