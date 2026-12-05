#ifndef CAJON_H
#define CAJON_H

#include <string>
using std::string;

class Cajon {
private:
    int idCajon;
    string estado;
    string zona;

public:
    // Constructores
    Cajon(int _idCajon, string _estado, string _zona);

    // Métodos
    void actualizarEstado(const string& nuevoEstado);
    void liberar();


    // Getters
    int getIdCajon() const;
    string getEstado() const;
    string getZona() const;

    // Setters
    void setEstado(const string& estado);
    void setZona(const string& zona);

    
};

#endif