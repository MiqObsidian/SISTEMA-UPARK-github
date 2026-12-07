#ifndef AUTH_CONTROLLER_H
#define AUTH_CONTROLLER_H

#include <chrono>
#include <map>
#include <string>

#include "Sesion.h"
#include "../DTO/ResultadoDTO.h"
#include "../Service/AuthService.h"

using std::string;

class AuthController {
private:
    // Intentos fallidos de inicio de sesion por usuario (solo en memoria)
    struct Intentos {
        int fallos = 0;
        std::chrono::steady_clock::time_point bloqueadoHasta{};
    };

    static constexpr int MAX_INTENTOS = 3;
    static constexpr int MINUTOS_BLOQUEO = 5;

    AuthService& servicio;
    Sesion& sesion;
    std::map<string, Intentos> intentos;

    // Minusculas y sin espacios en los extremos (clave del bloqueo)
    static string normalizar(const string& usuario);

    // Texto del aviso de bloqueo
    static string mensajeBloqueo(int segundos);

public:
    // Constructor
    AuthController(AuthService& servicio, Sesion& sesion);

    // Iniciar sesion. En "dato" devuelve el rol (Admin u Operador),
    // o "BLOQUEADA" si la cuenta esta bloqueada por intentos fallidos.
    ResultadoDTO iniciarSesion(const string& usuario, const string& contrasena);

    // Cerrar la sesion actual
    ResultadoDTO cerrarSesion();

    // Cambiar la contrasena de la sesion actual
    ResultadoDTO cambiarContrasena(const string& contrasenaActual, const string& contrasenaNueva);

    // Restablecer la contrasena de una cuenta (solo Admin)
    ResultadoDTO restablecerContrasena(int idCuenta, const string& contrasenaNueva);

    // Segundos que faltan para que termine el bloqueo de ese usuario (0 si no esta bloqueado)
    int segundosBloqueo(const string& usuario) const;

    // Sesion actual (para mostrar nombre y rol en la View)
    const Sesion& sesionActual() const;
};

#endif