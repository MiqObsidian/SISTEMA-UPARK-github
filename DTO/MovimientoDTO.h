#ifndef MOVIMIENTO_DTO_H
#define MOVIMIENTO_DTO_H

#include <string>

using std::string;

struct MovimientoDTO {
    string idRegistro;
    string placa;
    string nombreBeneficiario;
    string tipoMovimiento;   // "Entrada" o "Salida"
    string fechaHora;        // "AAAA-MM-DD HH:MM:SS"
    string numCajon;
};

#endif