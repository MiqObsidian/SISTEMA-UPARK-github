#ifndef VEHICULO_H
#define VEHICULO_H

#include <string>

using std::string;

class Vehiculo {
private:
    string idVehiculo;
    string placa;
    string marca;
    string modelo;
    string idBeneficiario;

public:
    // Constructores
    Vehiculo(string _idVehiculo, string _placa, string _marca, string _modelo, string _idBeneficiario);

    // Métodos
    void actualizarDatos();
    void verificarAutorizacion();

    // Getters
    /*
    Para los Getters utilizamos la palabra reservada "const", despues de cada metodo getter,
    por ser una buena practica de programación, ya que con "const" le indicamos que ese método
    no puede modificar los parametros de ese objeto
    */
    string getIdVehiculo() const;
    string getPlaca() const;
    string getMarca() const;
    string getModelo() const;
    string getIdBeneficiario() const;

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
};

#endif