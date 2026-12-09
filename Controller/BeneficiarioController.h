#ifndef BENEFICIARIO_CONTROLLER_H
#define BENEFICIARIO_CONTROLLER_H

#include <string>
#include <vector>

#include "Sesion.h"
#include "../DTO/ResultadoDTO.h"
#include "../DTO/BeneficiarioDTO.h"
#include "../DTO/VehiculoDTO.h"
#include "../Service/BeneficiarioService.h"
#include "../Service/VehiculoService.h"

using std::string;
using std::vector;

class BeneficiarioController {
private:
    BeneficiarioService& beneficiarios;
    VehiculoService& vehiculos;
    const Sesion& sesion;

public:
    // Constructor
    BeneficiarioController(BeneficiarioService& beneficiarios, VehiculoService& vehiculos, const Sesion& sesion);

    // Admin
    ResultadoDTO registrar(const BeneficiarioDTO& datos);
    ResultadoDTO registrar(const BeneficiarioDTO& datos, const string& contrasena);
    ResultadoDTO actualizar(const BeneficiarioDTO& datos);
    ResultadoDTO renovarPeriodo(const string& identificador, const string& periodo,
                                const string& inicio, const string& fin);
    ResultadoDTO darDeBaja(const string& identificador);
    ResultadoDTO reactivar(const string& identificador);
    ResultadoDTO listar(vector<BeneficiarioDTO>& lista);
    ResultadoDTO cambiarCajon(const string& identificador, int numCajon, const string& zona);

    // Admin u Operador
    ResultadoDTO consultar(const string& identificador, BeneficiarioDTO& beneficiario);
    ResultadoDTO periodoVigente(const string& identificador, bool& vigente);
    ResultadoDTO consultarVehiculos(const string& identificador, vector<VehiculoDTO>& lista);
    ResultadoDTO registrarVehiculo(const string& identificador, const VehiculoDTO& datos);
    ResultadoDTO actualizarVehiculo(const string& identificador, const VehiculoDTO& datos);
};

#endif