#ifndef VEHICULO_REPOSITORY_H
#define VEHICULO_REPOSITORY_H

#include <vector>
#include <string>

#include "../Database/ConexionBD.h"
#include "../DTO/VehiculoDTO.h"

using std::vector;
using std::string;

class VehiculoRepository {
private:
    ConexionBD& conexion;
    string ultimoError;

public:
    // Constructor
    explicit VehiculoRepository(ConexionBD& conexion);

    // Insertar un vehiculo (maximo 3 por beneficiario). Devuelve el id generado.
    bool insertar(const VehiculoDTO& vehiculo, int& idGenerado);

    // Listar los vehiculos de un beneficiario
    vector<VehiculoDTO> obtenerPorBeneficiario(int idBeneficiario);

    // Contar los vehiculos de un beneficiario. Devuelve -1 si hubo error.
    int contarPorBeneficiario(int idBeneficiario);

    // Modificar los datos de un vehiculo (idVehiculo e idBeneficiario del DTO)
    bool actualizar(const VehiculoDTO& vehiculo);

    // Consultar el último error
    string getUltimoError() const;
};

#endif