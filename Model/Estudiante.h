#ifndef ESTUDIANTE_H
#define ESTUDIANTE_H

#include <string>
#include "Usuario.h"

using std::string;

class Estudiante : public Usuario {
private:
    string numBoleta;

public:
    // Constructores
    Estudiante(const string& id_cuenta, const string& estado, const string& fecha_creacion, const string& correo, const string& contrasena, const string& telefono, const string& nombre, const string& apellido, const string& periodoAutorizacion, const string& cajonAsignado, const string& areaEstacionamiento, const string& numBoleta);

    // Getter
    string getNumBoleta() const;


    // Setter
    void setNumBoleta(const string& numBoleta);
};

#endif