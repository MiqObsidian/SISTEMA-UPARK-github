#ifndef SESION_H
#define SESION_H

#include <string>

#include "../DTO/CuentaDTO.h"

using std::string;

class Sesion {
private:
    bool activa;
    CuentaDTO cuenta;   // Sin hash de contrasena

public:
    // Constructor
    Sesion();

    void iniciar(const CuentaDTO& cuenta);
    void cerrar();

    bool estaActiva() const;
    bool esAdmin() const;
    bool esOperador() const;

    int getIdCuenta() const;
    string getUsuario() const;
    string getNombreCompleto() const;
    string getRol() const;
};

#endif