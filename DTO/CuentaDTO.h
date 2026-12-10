#ifndef CUENTA_DTO_H
#define CUENTA_DTO_H

#include <string>

using std::string;

struct CuentaDTO {
    string idCuenta;
    string usuario;
    string contrasenaHash;   // Solo para el Service. Nunca enviarlo a la View.
    string estado;
    string nombre;
    string apellido;
    string correo;
    string telefono;
    string tipoCuenta;

    string rol;              // "Admin" u "Operador"
    string nivelAcceso;      // Solo Admin
    string turno;            // Solo Operador
};

#endif