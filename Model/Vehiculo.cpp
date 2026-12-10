#include "Vehiculo.h"
#include <iostream>

using namespace std;
using std::string;

//Contructor
Vehiculo::Vehiculo(int _idVehiculo, string _placa, string _marca, string _modelo, int _idBeneficiario, string _color, string _tipo)
        : idVehiculo(_idVehiculo), placa(_placa), marca(_marca), modelo(_modelo), idBeneficiario(_idBeneficiario), color(_color), tipo(_tipo){}


// Getters
int Vehiculo::getIdVehiculo() const {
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

int Vehiculo::getIdBeneficiario() const {
    return idBeneficiario;
}

string Vehiculo::getColor() const {
    return color;
}

string Vehiculo::getTipo() const {
    return tipo;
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

void Vehiculo::setColor(const string& color) {
    this->color = color;
}

void Vehiculo::setTipo(const string& tipo) {
    this->tipo = tipo;
}