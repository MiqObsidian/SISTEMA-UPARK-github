#ifndef CAJON_REPOSITORY_H
#define CAJON_REPOSITORY_H

#include <vector>
#include <string>

#include "../Database/ConexionBD.h"
#include "../DTO/CajonDTO.h"

using std::vector;
using std::string;

class CajonRepository {
private:
    ConexionBD& conexion;
    string ultimoError;

    // Lee las 4 columnas de un cajon desde una Sentencia ya ejecutada
    // (se define en el .cpp, no hace falta declarar Sentencia aqui).

public:
    // Constructor
    explicit CajonRepository(ConexionBD& conexion);

    // Buscar un cajon por su id
    bool buscarPorId(int idCajon, CajonDTO& resultado);

    // Buscar un cajon por su numero y nombre de zona
    bool buscarPorNumeroYZona(int numCajon, const string& zona, CajonDTO& resultado);

    // Cambiar el estado: "Libre", "Ocupado" o "Deshabilitado"
    bool cambiarEstado(int idCajon, const string& nuevoEstado);

    // Listar cajones por estado
    vector<CajonDTO> listarPorEstado(const string& estado);

        // Indica si hay un vehiculo dentro asociado a este cajon (el de su beneficiario)
    bool hayVehiculoDentro(int idCajon, bool& dentro);

    // Consultar el último error
    string getUltimoError() const;
};

#endif