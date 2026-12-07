#ifndef REGISTRO_DTO_H
#define REGISTRO_DTO_H

#include <string>

using std::string;

struct RegistroDTO {
    string idRegistro;
    string idVehiculo;
    string idBeneficiario;
    string idOperador;

    string placa;
    string nombreBeneficiario;
    string numCajon;

    string fechaHoraEntrada;   // "AAAA-MM-DD HH:MM:SS"
    string fechaHoraSalida;    // vacio si el vehiculo sigue dentro
    string solicitudSalida;    // "0" o "1"
    string tiempoMinutos;      // hasta la salida, o hasta ahora si sigue dentro
    string zona;
    string identificadorBeneficiario;
};

#endif