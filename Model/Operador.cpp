#include "Operador.h"
#include <iostream>

using namespace std;

// Constructor
Operador::Operador(const string& id_cuenta, const string& estado, const string& fecha_creacion, const string& correo, const string& contrasena, const string& telefono, const string& nombre, const string& apellido, const string& id_operador, const string& turno)
    : CuentaPerfil(id_cuenta, estado, fecha_creacion, correo, contrasena, telefono, nombre, apellido),
      id_operador(id_operador), turno(turno) {}

// Getters
string Operador::getIdOperador() const {
    return id_operador;
}

string Operador::getTurno() const {
    return turno;
}


// Setter
void Operador::setTurno(const string& turno) {
    this->turno = turno;
}

// Métodos (provisionales)
void Operador::registrarEntrada() {
    cout << "Registro de entrada pendiente." << endl;
}

void Operador::registrarSalida() {
    cout << "Registro de salida pendiente." << endl;
}

void Operador::consultarOcupacion() {
    cout << "Consulta de ocupacion pendiente." << endl;
}