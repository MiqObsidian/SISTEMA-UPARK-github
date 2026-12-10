#ifndef VEHICULO_DTO_H
#define VEHICULO_DTO_H

#include <string>

using std::string;

struct VehiculoDTO {
    string idVehiculo;
    string placa;
    string marca;
    string modelo;
    string idBeneficiario;
    string color;
    string tipo;
};

#endif