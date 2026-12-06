#ifndef REGISTRO_REPOSITORY_H
#define REGISTRO_REPOSITORY_H

#include <vector>
#include <string>

#include "../Database/ConexionBD.h"
#include "../DTO/RegistroDTO.h"

using std::vector;
using std::string;

class RegistroRepository {
private:
    ConexionBD& conexion;
    string ultimoError;

public:
    // Constructor
    explicit RegistroRepository(ConexionBD& conexion);

    // Registrar la entrada de un vehiculo y marcar su cajon como Ocupado.
    // Devuelve el id del registro generado.
    bool registrarEntrada(int idVehiculo, int idOperador, int& idRegistro);

    // El beneficiario avisa que se va a retirar (marca Solicitud_Salida)
    bool solicitarSalida(int idRegistro);

    // Confirmar la salida: registra la hora y libera el cajon
    bool registrarSalida(int idRegistro);

    // Vehiculos que estan dentro ahora (registros sin salida)
    vector<RegistroDTO> obtenerVehiculosDentro();

    // Historial de movimientos de un beneficiario (mas reciente primero)
    vector<RegistroDTO> obtenerHistorialPorBeneficiario(int idBeneficiario);

    // Consultar el último error
    string getUltimoError() const;
};

#endif