#ifndef USUARIO_H
#define USUARIO_H

#include <string>
#include <vector>
#include "CuentaPerfil.h"
#include "Vehiculo.h"

using std::string;
using std::vector;

class Usuario : public CuentaPerfil {
protected:
    string periodoAutorizacion;
    vector<Vehiculo> vehiculos;
    int idCajon;
    string zona;
    int idBeneficiario = 0;

public:
    // Constructores
    Usuario(int id_cuenta, const string& estado, const string& fecha_creacion, const string& correo, const string& contrasenaHash, const string& telefono, const string& nombre, const string& apellido, const string& periodoAutorizacion, int idCajon, const string& zona);

    virtual ~Usuario() = default;

    // Getters
    string getPeriodoAutorizacion() const;
    vector<Vehiculo> getVehiculos() const;
    int getIdCajon() const;
    string getZona() const;
    int getIdBeneficiario() const; // SQL Server


    // Setters
    void setPeriodoAutorizacion(const string& periodoAutorizacion);
    void setIdCajon(int idCajon);
    void setIdBeneficiario(int id); // SQL Server

    // Métodos
    bool asociarVehiculo(const Vehiculo& vehiculo);
    void asociarAreaEstacionamiento(int idCajon);

};

#endif