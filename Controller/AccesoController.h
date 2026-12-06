#ifndef ACCESO_CONTROLLER_H
#define ACCESO_CONTROLLER_H

#include <string>
#include <vector>

#include "Sesion.h"
#include "../DTO/ResultadoDTO.h"
#include "../DTO/RegistroDTO.h"
#include "../Service/AccesoService.h"

using std::string;
using std::vector;

class AccesoController {
private:
    AccesoService& servicio;
    const Sesion& sesion;

public:
    // Constructor
    AccesoController(AccesoService& servicio, const Sesion& sesion);

    // Operador: registra la entrada (el id del operador sale de la sesion)
    ResultadoDTO registrarEntrada(const string& identificador, const string& placa);

    // Sin sesion: el beneficiario avisa que se va a retirar
    ResultadoDTO solicitarSalida(const string& identificador);

    // Operador: confirma la salida
    ResultadoDTO confirmarSalida(const string& identificador);

    // Admin u Operador: vehiculos que estan dentro
    ResultadoDTO consultarVehiculosDentro(vector<RegistroDTO>& lista);

    // Admin: historial de entradas y salidas de un beneficiario
    ResultadoDTO consultarHistorial(const string& identificador, vector<RegistroDTO>& lista);
};

#endif