#include "Docente.h"

Docente::Docente(const string& id_cuenta, const string& estado, const string& fecha_creacion, const string& correo, const string& contrasena, const string& telefono, const string& nombre, const string& apellido, const string& periodoAutorizacion, const string& cajonAsignado, const string& areaEstacionamiento, const string& numEmpleado)
    : Usuario(id_cuenta, estado, fecha_creacion, correo, contrasena, telefono, nombre, apellido, periodoAutorizacion, cajonAsignado, areaEstacionamiento),
      numEmpleado(numEmpleado) {
}

string Docente::getNumEmpleado() const {
    return numEmpleado;
}

void Docente::setNumEmpleado(const string& numEmpleado) {
    this->numEmpleado = numEmpleado;
}