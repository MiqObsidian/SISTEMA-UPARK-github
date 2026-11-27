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
    Docente(const string& id_cuenta, const string& estado, const string& fecha_creacion, const string& correo, const string& contrasena, const string& telefono, const string& nombre, const string& apellido, const string& periodoAutorizacion, const string& cajonAsignado, const string& areaEstacionamiento, const string& numEmpleado);

    // Getter
    string getNumEmpleado() const;


    //Setter
    void setNumEmpleado(const string& numEmpleado);
};

#endif