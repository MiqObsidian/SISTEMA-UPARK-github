#ifndef DASHBOARD_CONTROLLER_H
#define DASHBOARD_CONTROLLER_H

#include <vector>

#include "Sesion.h"
#include "../DTO/ResultadoDTO.h"
#include "../DTO/ResumenDTO.h"
#include "../DTO/MovimientoDTO.h"
#include "../Service/DashboardService.h"

using std::vector;

class DashboardController {
private:
    DashboardService& servicio;
    const Sesion& sesion;

public:
    // Constructor
    DashboardController(DashboardService& servicio, const Sesion& sesion);

    // Admin u Operador
    ResultadoDTO resumen(ResumenDTO& resumen);
    ResultadoDTO ultimosMovimientos(int cantidad, vector<MovimientoDTO>& lista);
};

#endif