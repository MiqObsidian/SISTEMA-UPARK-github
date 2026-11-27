#include "Estudiante.h"

Estudiante::Estudiante(const string& id_cuenta, const string& estado, const string& fecha_creacion, const string& correo, const string& contrasena, const string& telefono, const string& nombre, const string& apellido, const string& periodoAutorizacion, const string& cajonAsignado, const string& areaEstacionamiento, const string& numBoleta)
          : Usuario(id_cuenta, estado, fecha_creacion, correo, contrasena, telefono, nombre, apellido, periodoAutorizacion, cajonAsignado, areaEstacionamiento),
      numBoleta(numBoleta) {

}

string Estudiante::getNumBoleta() const {
    return numBoleta;
}

void Estudiante::setNumBoleta(const string& numBoleta) {
    this->numBoleta = numBoleta;
}