#include "Admin.h"

using namespace std;

// Constructor
Admin::Admin(int id_cuenta, const string& estado, const string& fecha_creacion, const string& correo, const string& contrasenaHash, const string& telefono, const string& nombre, const string& apellido, int id_admin, const string& nivel_acceso)
    : CuentaPerfil(id_cuenta, estado, fecha_creacion, correo, contrasenaHash, telefono, nombre, apellido), id_admin(id_admin), nivel_acceso(nivel_acceso) {}

// Getters
int Admin::getIdAdmin() const {
    return id_admin;
}

string Admin::getNivelAcceso() const {
    return nivel_acceso;
}


// Setter
void Admin::setNivelAcceso(const string& nivel_acceso) {
    this->nivel_acceso = nivel_acceso;
}
