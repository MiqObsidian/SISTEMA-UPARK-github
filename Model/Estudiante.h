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
    Estudiante(int id_cuenta, const string& estado, const string& fecha_creacion, const string& correo, const string& contrasenaHash, const string& telefono, const string& nombre, const string& apellido, const string& periodoAutorizacion, int idCajon, const string& zona, const string& numBoleta);

    // Getter
    string getNumBoleta() const;


    // Setter
    void setNumBoleta(const string& numBoleta);

    // POLIMORFISMO: Estudiante escribe su propia version de obtenerRol()
    virtual string obtenerRol() const {
        return "Estudiante";
    }
};

#endif
