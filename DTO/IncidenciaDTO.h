#ifndef INCIDENCIA_DTO_H
#define INCIDENCIA_DTO_H

#include <string>

using std::string;

struct IncidenciaDTO {
    string idIncidencia;
    string tipoIncidencia;
    string descripcion;
    string estado;          // "Abierta" o "Resuelta"
    string fechaCreacion;   // "AAAA-MM-DD"
    string idRegistro;
    string idOperador;
    string nombreBeneficiario;
    string placaVehiculo;
};

#endif