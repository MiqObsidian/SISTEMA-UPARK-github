#ifndef INCIDENCIA_H
#define INCIDENCIA_H

#include <string>
#include <ctime>

using std::string;

class Incidencia {
private:
    int id_incidencia;
    string tipo_incidencia;
    string descripcion;
    string estado;
    time_t fecha_creacion;
    int idRegistro;
    int idOperador;

    // CLASE AMIGA: el Operador puede acceder a los atributos privados de la Incidencia
    friend class Operador;

public:
    // Constructor
    Incidencia(int id_incidencia, const string& tipo_incidencia, const string& descripcion, const string& estado, time_t fecha_creacion, int idRegistro, int idOperador);

    // Métodos del diagrama
    void registrarIncidencia();
    void consultarIncidencia() const;
    void actualizarEstado(const string& nuevoEstado);
    
    // Getters
    int getIdIncidencia() const;
    string getTipoIncidencia() const;
    string getDescripcion() const;
    string getEstado() const;
    time_t getFechaCreacion() const;
    int getIdRegistro() const;
    int getIdOperador() const;

    
};

#endif
