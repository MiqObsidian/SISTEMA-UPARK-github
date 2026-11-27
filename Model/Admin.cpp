#include "Admin.h"
#include <iostream>

using namespace std;

// Constructor
Admin::Admin(const string& id_cuenta, const string& estado, const string& fecha_creacion, const string& correo, const string& contrasena, const string& telefono, const string& nombre, const string& apellido, const string& id_admin, const string& nivel_acceso)
    : CuentaPerfil(id_cuenta, estado, fecha_creacion, correo, contrasena, telefono, nombre, apellido), id_admin(id_admin), nivel_acceso(nivel_acceso) {}

// Getters
string Admin::getIdAdmin() const {
    return id_admin;
}

string Admin::getNivelAcceso() const {
    return nivel_acceso;
}


// Setter
void Admin::setNivelAcceso(const string& nivel_acceso) {
    this->nivel_acceso = nivel_acceso;
}

// Métodos (provisionales)
void Admin::registrarBeneficiarios() {
    cout << "Registro de beneficiarios pendiente." << endl;
}

void Admin::actualizarInformacion() {
    cout << "Actualizacion de informacion pendiente." << endl;
}

void Admin::administrarCajones() {
    cout << "Administracion de cajones pendiente." << endl;
}

void Admin::consultarReportes() {
    cout << "Consulta de reportes pendiente." << endl;
}

void Admin::bajaBeneficiario() {
    cout << "Baja de beneficiario pendiente." << endl;
}

void Admin::asignarCajon() {
    cout << "Asignacion de cajon pendiente." << endl;
}

void Admin::asignarAreaEstacionamiento() {
    cout << "Asignacion de area de estacionamiento pendiente." << endl;
}

void Admin::consultarEntrada() {
    cout << "Consulta de entrada pendiente." << endl;
}

void Admin::consultarSalida() {
    cout << "Consulta de salida pendiente." << endl;
}