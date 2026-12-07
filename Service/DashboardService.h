#ifndef DASHBOARD_SERVICE_H
#define DASHBOARD_SERVICE_H

#include <string>
#include <vector>

#include "../DTO/ResultadoDTO.h"
#include "../DTO/ResumenDTO.h"
#include "../DTO/MovimientoDTO.h"
#include "../Repository/RegistroRepository.h"
#include "../Repository/CajonRepository.h"
#include "../Repository/IncidenciaRepository.h"

using std::string;
using std::vector;

class DashboardService {
private:
    RegistroRepository& registros;
    CajonRepository& cajones;
    IncidenciaRepository& incidencias;

public:
    // Constructor
    DashboardService(RegistroRepository& registros, CajonRepository& cajones, IncidenciaRepository& incidencias);

    // Numeros del dia: vehiculos dentro, entradas y salidas de hoy, cajones e incidencias
    ResultadoDTO resumen(ResumenDTO& resumen);

    // Ultimas entradas y salidas, la mas reciente primero
    ResultadoDTO ultimosMovimientos(int cantidad, vector<MovimientoDTO>& lista);
};

#endif