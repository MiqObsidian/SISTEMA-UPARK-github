#ifndef OPERADOR_H
#define OPERADOR_H

#include <string>
#include "CuentaPerfil.h"

using std::string;

class Operador : public CuentaPerfil {
private:
    string id_operador;
    string turno;

public:
    // Constructor
    Operador(const string& id_cuenta, const string& estado, const string& fecha_creacion, const string& correo, const string& contrasena, const string& telefono, const string& nombre, const string& apellido, const string& id_operador, const string& turno);

    // Métodos
    void registrarEntrada();
    void registrarSalida();
    void consultarOcupacion();

    // Getters
    string getIdOperador() const;
    string getTurno() const;

    
    // Setter
    void setTurno(const string& turno);


};

#endif