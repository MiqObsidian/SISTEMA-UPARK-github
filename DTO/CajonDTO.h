#ifndef CAJON_DTO_H
#define CAJON_DTO_H

#include <string>

using std::string;

struct CajonDTO {
    string idCajon;
    string numCajon;
    string estado;
    string zona;
    string seccion;
    int fila = 1;
    string tipoVehiculo;
    string fabricanteVehiculo;
    string modeloVehiculo;
    string placaVehiculo;
};

#endif