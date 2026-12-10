#include "Cajon.h"
#include <iostream>

using std::string;
using namespace std;



// Constructor
Cajon::Cajon(int _idCajon, string _estado, string _zona): idCajon{_idCajon}, estado(_estado), zona(_zona){}

// Métodos
void Cajon::actualizarEstado(const string& nuevoEstado) {
    estado = nuevoEstado;
}

void Cajon::liberar() {
    estado = "Libre";
}


// Getters
int Cajon::getIdCajon() const {
    return idCajon;
}

string Cajon::getEstado() const {
    return estado;
}

string Cajon::getZona() const {
    return zona;
}


// Setters
void Cajon::setEstado(const string& estado) {
    this->estado = estado;
}

void Cajon::setZona(const string& zona) {
    this->zona = zona;
}

