#ifndef VEHICULO_SERVICE_H
#define VEHICULO_SERVICE_H

#include <string>
#include <vector>

#include "../DTO/ResultadoDTO.h"
#include "../DTO/VehiculoDTO.h"
#include "../Repository/BeneficiarioRepository.h"
#include "../Repository/VehiculoRepository.h"

using std::string;
using std::vector;

class VehiculoService {
private:
    BeneficiarioRepository& beneficiarios;
    VehiculoRepository& vehiculos;

public:
    // Constructor
    VehiculoService(BeneficiarioRepository& beneficiarios, VehiculoRepository& vehiculos);

    // Asociar un vehiculo a un beneficiario (maximo 3)
    ResultadoDTO registrar(const string& identificador, VehiculoDTO datos);

    // Modificar un vehiculo (datos.idVehiculo indica cual). Sirve para cambiar placas.
    ResultadoDTO actualizar(const string& identificador, VehiculoDTO datos);

    // Vehiculos de un beneficiario
    ResultadoDTO consultar(const string& identificador, vector<VehiculoDTO>& lista);
};

#endif