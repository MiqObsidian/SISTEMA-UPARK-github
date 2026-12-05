#include "Docente.h"

Docente::Docente(int id_cuenta, const string& estado, const string& fecha_creacion, const string& correo, const string& contrasenaHash, const string& telefono, const string& nombre, const string& apellido, const string& periodoAutorizacion, int idCajon, const string& zona, const string& numEmpleado)
    : Usuario(id_cuenta, estado, fecha_creacion, correo, contrasenaHash, telefono, nombre, apellido, periodoAutorizacion, idCajon, zona),
      numEmpleado(numEmpleado) {
}

string Docente::getNumEmpleado() const {
    return numEmpleado;
}

void Docente::setNumEmpleado(const string& numEmpleado) {
    this->numEmpleado = numEmpleado;
}