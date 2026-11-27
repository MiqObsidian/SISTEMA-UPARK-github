#ifndef INCIDENCIA_H
#define INCIDENCIA_H

#include <string>
#include <ctime>

using std::string;

class Incidencia {
private:
    string id_incidencia;
    string tipo_incidencia;
    string descripcion;
    string estado;
    time_t fecha_creacion;
    string id_cuenta;

public:
    // Constructor
    Incidencia(const string& id_incidencia, const string& tipo_incidencia, const string& descripcion, const string& estado, time_t fecha_creacion, const string& id_cuenta);

    // Métodos del diagrama
    void registrarIncidencia();
    void consultarIncidencia() const;
    void actualizarEstado(const string& nuevoEstado);
    
    // Getters
    string getIdIncidencia() const;
    string getTipoIncidencia() const;
    string getDescripcion() const;
    string getEstado() const;
    time_t getFechaCreacion() const;
    string getIdCuenta() const;

    
};

#endif