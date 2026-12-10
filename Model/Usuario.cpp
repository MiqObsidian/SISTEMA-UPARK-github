#include "Usuario.h"
// #include <sstream>

using namespace std;



// Constructor con parámetros
Usuario::Usuario(int id_cuenta, const string& estado, const string& fecha_creacion, const string& correo, const string& contrasenaHash, const string& telefono, const string& nombre, const string& apellido, const string& periodoAutorizacion, int idCajon, const string& zona)
        : CuentaPerfil(id_cuenta, estado, fecha_creacion, correo, contrasenaHash, telefono, nombre, apellido) {
    this->periodoAutorizacion = periodoAutorizacion;
    this->idCajon = idCajon;
    this->zona = zona;
}

// Getters
string Usuario::getPeriodoAutorizacion() const {
    return periodoAutorizacion;
}

vector<Vehiculo> Usuario::getVehiculos() const {
    return vehiculos;
}

int Usuario::getIdCajon() const {
    return idCajon;
}

string Usuario::getZona() const {
    return zona;
}

// SQL Server
int Usuario::getIdBeneficiario() const {
    return idBeneficiario;
}


// Setters
void Usuario::setPeriodoAutorizacion(const string& periodoAutorizacion) {
    this->periodoAutorizacion = periodoAutorizacion;
}

void Usuario::setIdCajon(int idCajon) {
    this->idCajon = idCajon;
}

// SQL Server
void Usuario::setIdBeneficiario(int id) {
    idBeneficiario = id;
}

// Asociar vehículo
bool Usuario::asociarVehiculo(const Vehiculo& vehiculo) {
    if (vehiculos.size() >= 3) {
        return false;
    }

    vehiculos.push_back(vehiculo); // push_back: Añade un nuevo elemento al final del contenedor y aumenta su tamaño en uno
    return true;                   // Es un método propio de <vector>
}

// Asociar cajón
void Usuario::asociarAreaEstacionamiento(int idCajon) {
    this->idCajon = idCajon;
}