#ifndef CAJON_CONTROLLER_H
#define CAJON_CONTROLLER_H

#include <string>
#include <vector>

#include "Sesion.h"
#include "../DTO/ResultadoDTO.h"
#include "../DTO/CajonDTO.h"
#include "../DTO/ZonaDTO.h"
#include "../Service/CajonService.h"

using std::string;
using std::vector;

class CajonController {
private:
    CajonService& servicio;
    const Sesion& sesion;

public:
    // Constructor
    CajonController(CajonService& servicio, const Sesion& sesion);

    // Admin u Operador
    ResultadoDTO consultar(int numCajon, const string& zona, CajonDTO& cajon);
    ResultadoDTO listarPorEstado(const string& estado, vector<CajonDTO>& lista);
    ResultadoDTO listarTodos(vector<CajonDTO>& lista);
    ResultadoDTO listarZonas(vector<ZonaDTO>& zonas);
    ResultadoDTO agregar(const string& zona, const string& seccion, int fila);
    ResultadoDTO cambiarUbicacion(int idCajon, const string& seccion, int fila);
    ResultadoDTO resumen(int& libres, int& ocupados, int& deshabilitados);

    // Admin: nuevoEstado = "Libre" o "Deshabilitado"
    ResultadoDTO cambiarEstado(int numCajon, const string& zona, const string& nuevoEstado);
};

#endif