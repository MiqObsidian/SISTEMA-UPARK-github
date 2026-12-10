#ifndef VEHICULO_H
#define VEHICULO_H

#include <string>

using std::string;

class Vehiculo {
private:
    int idVehiculo;
    string placa;
    string marca;
    string modelo;
    int idBeneficiario;
    string color;
    string tipo;

    // CLASE AMIGA: el Usuario puede acceder a los atributos privados de sus vehiculos
    friend class Usuario;

public:
    // Constructores
    Vehiculo(int _idVehiculo, string _placa, string _marca, string _modelo, int _idBeneficiario, string _color, string _tipo);

    // Getters
    /*
    Para los Getters utilizamos la palabra reservada "const", despues de cada metodo getter,
    por ser una buena practica de programación, ya que con "const" le indicamos que ese método
    no puede modificar los parametros de ese objeto
    */
    int getIdVehiculo() const;
    string getPlaca() const;
    string getMarca() const;
    string getModelo() const;
    int getIdBeneficiario() const;
    string getColor() const;
    string getTipo() const;

    // Setters
    /* 
    Para los Setter utilizamos la palabra reservada "const" antes del parametro, por las
    buenas practicas de programación y por la misma que razón que la utilizamos en los Getters,
    de esta manera los métodos Setters solo nos permiten consultar el parametro pero no modificarlo
    directamente.
    Y el & le pasamos el valor por referencia, esto evita problemas de memoria
    */
    void setPlaca(const string& placa);
    void setMarca(const string& marca);
    void setModelo(const string& modelo);
    void setColor(const string& color);
    void setTipo(const string& tipo);
};

#endif