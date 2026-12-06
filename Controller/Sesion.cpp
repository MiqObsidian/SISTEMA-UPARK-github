#include "Sesion.h"

using namespace std;

// Constructor
Sesion::Sesion() : activa(false) {
}

// Abrir sesion con la cuenta autenticada
void Sesion::iniciar(const CuentaDTO& cuenta) {
    this->cuenta = cuenta;
    activa = true;
}

// Cerrar sesion
void Sesion::cerrar() {
    cuenta = CuentaDTO();
    activa = false;
}

bool Sesion::estaActiva() const {
    return activa;
}

bool Sesion::esAdmin() const {
    return activa && cuenta.rol == "Admin";
}

bool Sesion::esOperador() const {
    return activa && cuenta.rol == "Operador";
}

// El id de cuenta es tambien el id de Admin u Operador
int Sesion::getIdCuenta() const {
    return activa ? stoi(cuenta.idCuenta) : 0;
}

string Sesion::getUsuario() const {
    return cuenta.usuario;
}

string Sesion::getNombreCompleto() const {
    return cuenta.nombre + " " + cuenta.apellido;
}

string Sesion::getRol() const {
    return cuenta.rol;
}