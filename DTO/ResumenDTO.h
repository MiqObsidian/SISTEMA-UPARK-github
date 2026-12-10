#ifndef RESUMEN_DTO_H
#define RESUMEN_DTO_H

#include <string>

using std::string;

struct ResumenDTO {
    string vehiculosDentro;
    string entradasHoy;
    string salidasHoy;
    string cajonesLibres;
    string cajonesOcupados;
    string solicitudesPendientes;   // vehiculos dentro que ya pidieron salir
    string incidenciasActivas;
};

#endif