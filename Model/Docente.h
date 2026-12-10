#ifndef DOCENTE_H
#define DOCENTE_H

#include <string>
#include "Usuario.h"

using std::string;

class Docente : public Usuario {
private:
    string numEmpleado;

public:
    // Constructores
    Docente(int id_cuenta, const string& estado, const string& fecha_creacion, const string& correo, const string& contrasenaHash, const string& telefono, const string& nombre, const string& apellido, const string& periodoAutorizacion, int idCajon, const string& zona, const string& numEmpleado);

    // Getter
    string getNumEmpleado() const;


    //Setter
    void setNumEmpleado(const string& numEmpleado);

    // POLIMORFISMO: Docente escribe su propia version de obtenerRol()
    virtual string obtenerRol() const {
        return "Docente";
    }
};

#endif
