#include "Incidencia.h"
#include <iostream>

using namespace std;

// Constructor
Incidencia::Incidencia(int id_incidencia, const string& tipo_incidencia, const string& descripcion, const string& estado, time_t fecha_creacion, int idRegistro, int idOperador)
    : id_incidencia(id_incidencia), tipo_incidencia(tipo_incidencia), descripcion(descripcion), estado(estado), fecha_creacion(fecha_creacion), idRegistro(idRegistro), idOperador(idOperador) {}

    // Métodos (provisionales)
void Incidencia::registrarIncidencia() {
    cout << "Registro de incidencia pendiente." << endl;
}

void Incidencia::consultarIncidencia() const {
    cout << "ID: " << id_incidencia << endl;
    cout << "Tipo: " << tipo_incidencia << endl;
    cout << "Descripcion: " << descripcion << endl;
    cout << "Estado: " << estado << endl;
    cout << "Fecha: " << ctime(&fecha_creacion);
}

void Incidencia::actualizarEstado(const string& nuevoEstado) {
    estado = nuevoEstado;
}


// Getters
int Incidencia::getIdIncidencia() const {
    return id_incidencia;
}

string Incidencia::getTipoIncidencia() const {
    return tipo_incidencia;
}

string Incidencia::getDescripcion() const {
    return descripcion;
}

string Incidencia::getEstado() const {
    return estado;
}

time_t Incidencia::getFechaCreacion() const {
    return fecha_creacion;
}

int Incidencia::getIdRegistro() const {
    return idRegistro;
}

int Incidencia::getIdOperador() const {
    return idOperador;
}

