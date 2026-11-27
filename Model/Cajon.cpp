#include "Cajon.h"
#include <iostream>

using std::string;
using namespace std;



// Constructor
Cajon::Cajon(string _idCajon, string _estado, string _idUsuario, string _zona)
: idCajon{_idCajon}, estado(_estado), idUsuario(_idUsuario),zona(_zona){}

// Métodos
void Cajon::actualizarEstado(const string& nuevoEstado) {
    estado = nuevoEstado;
}

void Cajon::liberar() {
    estado = "Disponible";
}


// Getters
string Cajon::getIdCajon() const {
    return idCajon;
}

string Cajon::getEstado() const {
    return estado;
}

string Cajon::getIdUsuario() const {
    return idUsuario;
}

string Cajon::getZona() const {
    return zona;
}


// Setters
void Cajon::setEstado(const string& estado) {
    this->estado = estado;
}

void Cajon::setIdUsuario(const string& idUsuario) {
    this->idUsuario = idUsuario;
}

void Cajon::setZona(const string& zona) {
    this->zona = zona;
}

