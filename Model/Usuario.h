#ifndef USUARIO_H
#define USUARIO_H

#include <string>
#include <vector>
#include "CuentaPerfil.h"
#include "Vehiculo.h"
#include <ctime>

using std::string;
using std::vector;

class Usuario : public CuentaPerfil {
protected:
    string periodoAutorizacion;
    vector<Vehiculo> vehiculos;
    string cajonAsignado;
    string areaEstacionamiento;
    time_t  horaEntrada;
    time_t  horaSalida;
    double  tiempoPermanencia;

public:
    // Constructores
    Usuario(const string& id_cuenta, const string& estado, const string& fecha_creacion, const string& correo, const string& contrasena, const string& telefono, const string& nombre, const string& apellido, const string& periodoAutorizacion, const string& cajonAsignado, const string& areaEstacionamiento);

    virtual ~Usuario() = default;

    // Getters
    string getPeriodoAutorizacion() const;
    vector<Vehiculo> getVehiculos() const;
    string getCajonAsignado() const;
    string getAreaEstacionamiento() const;
    time_t  getHoraEntrada() const;
    time_t  getHoraSalida() const;
    double getTiempoPermanencia() const;
    int getIdBeneficiario() const; // SQL Server


    // Setters
    void setPeriodoAutorizacion(const string& periodoAutorizacion);
    void setCajonAsignado(const string& cajonAsignado);
    void setIdBeneficiario(int id); // SQL Server

    // Métodos
    bool asociarVehiculo(const Vehiculo& vehiculo);
    void asociarAreaEstacionamiento(const string& cajon);
    void registroEntrada(time_t  hora);
    void registroSalida(time_t  hora);
    void calcularTiempoEstancia();

};

#endif