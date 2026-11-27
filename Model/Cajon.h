#ifndef CAJON_H
#define CAJON_H

#include <string>
using std::string;

class Cajon {
private:
    string idCajon;
    string estado;
    string idUsuario;
    string zona;

public:
    // Constructores
    Cajon(string _idCajon, string _estado, string _idUsuario, string _zona);

    // Métodos
    void actualizarEstado(const string& nuevoEstado);
    void liberar();


    // Getters
    string getIdCajon() const;
    string getEstado() const;
    string getIdUsuario() const;
    string getZona() const;

    // Setters
    void setEstado(const string& estado);
    void setIdUsuario(const string& idUsuario);
    void setZona(const string& zona);

    
};

#endif