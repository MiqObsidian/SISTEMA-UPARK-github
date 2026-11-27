#include "Vehiculo.h"
#include <iostream>

using namespace std;
using std::string;

//Contructor
Vehiculo::Vehiculo(string _idVehiculo, string _placa, string _marca, string _modelo, string _idBeneficiario)
        : idVehiculo(_idVehiculo), placa(_placa), marca(_marca), modelo(_modelo), idBeneficiario(_idBeneficiario){}

// Actualizar datos del vehículo
void Vehiculo::actualizarDatos() {
    cout << "Actualizacion de datos del vehiculo pendiente."<< endl;
}

// Verificar autorización
void Vehiculo::verificarAutorizacion() {
    cout << "Verificacion de autorizacion pendiente."<< endl;
}


// Getters
string Vehiculo::getIdVehiculo() const {
    return idVehiculo;
}

string Vehiculo::getPlaca() const {
    return placa;
}

string Vehiculo::getMarca() const {
    return marca;
}

string Vehiculo::getModelo() const {
    return modelo;
}

string Vehiculo::getIdBeneficiario() const {
    return idBeneficiario;
}


// Setters
void Vehiculo::setPlaca(const string& placa) {
    this->placa = placa;
}

void Vehiculo::setMarca(const string& marca) {
    this->marca = marca;
}

void Vehiculo::setModelo(const string& modelo) {
    this->modelo = modelo;
}