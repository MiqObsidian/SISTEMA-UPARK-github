#include "Estudiante.h"

Estudiante::Estudiante(int id_cuenta, const string& estado, const string& fecha_creacion, const string& correo, const string& contrasenaHash, const string& telefono, const string& nombre, const string& apellido, const string& periodoAutorizacion, int idCajon, const string& zona, const string& numBoleta)
          : Usuario(id_cuenta, estado, fecha_creacion, correo, contrasenaHash, telefono, nombre, apellido, periodoAutorizacion, idCajon, zona),
      numBoleta(numBoleta) {

}

string Estudiante::getNumBoleta() const {
    return numBoleta;
}

void Estudiante::setNumBoleta(const string& numBoleta) {
    this->numBoleta = numBoleta;
}