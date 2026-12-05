#ifndef OPERADOR_H
#define OPERADOR_H

#include <string>
#include "CuentaPerfil.h"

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


};

#endif