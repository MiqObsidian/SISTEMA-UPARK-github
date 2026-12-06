#ifndef INCIDENCIA_CONTROLLER_H
#define INCIDENCIA_CONTROLLER_H

#include <string>
#include <vector>

#include "Sesion.h"
#include "../DTO/ResultadoDTO.h"
#include "../DTO/IncidenciaDTO.h"
#include "../Service/IncidenciaService.h"

using std::string;
using std::vector;

class IncidenciaController {
private:
    IncidenciaService& servicio;
    const Sesion& sesion;

public:
    // Constructor
    IncidenciaController(IncidenciaService& servicio, const Sesion& sesion);

    // Operador: el id del operador sale de la sesion (se ignora el del DTO)
    ResultadoDTO registrar(IncidenciaDTO datos);

    // Admin u Operador
    ResultadoDTO consultar(int idIncidencia, IncidenciaDTO& incidencia);
    ResultadoDTO listarPorEstado(const string& estado, vector<IncidenciaDTO>& lista);

    // Admin
    ResultadoDTO resolver(int idIncidencia);
    ResultadoDTO reabrir(int idIncidencia);
};

#endif