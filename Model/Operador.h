#ifndef OPERADOR_H
#define OPERADOR_H

#include <string>
#include <ctime>
#include "CuentaPerfil.h"
#include "Registro.h"
#include "Incidencia.h"

using std::string;

class Operador : public CuentaPerfil {
private:
    int id_operador;
    string turno;

public:
    // Constructor
    Operador(int id_cuenta, const string& estado, const string& fecha_creacion, const string& correo, const string& contrasenaHash, const string& telefono, const string& nombre, const string& apellido, int id_operador, const string& turno);

    // Métodos
    void registrarEntrada();
    void registrarSalida();
    void consultarOcupacion();

    // Getters
    int getIdOperador() const;
    string getTurno() const;

    
    // Setter
    void setTurno(const string& turno);

    // POLIMORFISMO: Operador escribe su propia version de los metodos virtuales de CuentaPerfil
    virtual string obtenerRol() const {
        return "Operador";
    }

    virtual string describirPermisos() const {
        return "Puede registrar entradas, salidas e incidencias";
    }

    // CLASE AMIGA: Operador es amiga de Registro, puede modificar sus atributos privados
    void registrarSalidaEnRegistro(Registro& registro, time_t horaSalida) {
        registro.fechaHoraSalida = horaSalida;
        registro.solicitudSalida = false;
    }

    // CLASE AMIGA: Operador es amiga de Incidencia, puede modificar sus atributos privados
    void cerrarIncidencia(Incidencia& incidencia) {
        incidencia.estado = "Cerrada";
    }


};

#endif
