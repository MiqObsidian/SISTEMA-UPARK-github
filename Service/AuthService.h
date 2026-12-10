#ifndef AUTH_SERVICE_H
#define AUTH_SERVICE_H

#include <string>

#include "../DTO/ResultadoDTO.h"
#include "../DTO/CuentaDTO.h"
#include "../Repository/CuentaRepository.h"

using std::string;

class AuthService {
private:
    CuentaRepository& cuentas;

    // Quita el prefijo tecnico de ODBC: deja solo el mensaje legible
    static string limpiarError(const string& error);

public:
    // Constructor
    explicit AuthService(CuentaRepository& cuentas);

    // Login. Si es correcto, llena "cuenta" (sin el hash) y devuelve el rol en "dato".
    ResultadoDTO iniciarSesion(const string& usuario, const string& contrasena, CuentaDTO& cuenta);

    // Asigna una contrasena a una cuenta (alta o restablecimiento hecho por el Admin)
    ResultadoDTO establecerContrasena(int idCuenta, const string& contrasenaNueva);

    // La propia persona cambia su contrasena
    ResultadoDTO cambiarContrasena(const string& usuario, const string& contrasenaActual, const string& contrasenaNueva);
};

#endif