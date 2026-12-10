#ifndef INCIDENCIA_SERVICE_H
#define INCIDENCIA_SERVICE_H

#include <string>
#include <vector>

#include "../DTO/ResultadoDTO.h"
#include "../DTO/IncidenciaDTO.h"
#include "../Repository/IncidenciaRepository.h"

using std::string;
using std::vector;

class IncidenciaService {
private:
    IncidenciaRepository& incidencias;

    // Base de resolver y reabrir
    ResultadoDTO cambiarEstado(int idIncidencia, const string& nuevoEstado);

public:
    // Constructor
    explicit IncidenciaService(IncidenciaRepository& incidencias);

    // Registrar una incidencia ligada a un registro y a un operador (nace Abierta)
    ResultadoDTO registrar(IncidenciaDTO datos);

    ResultadoDTO consultar(int idIncidencia, IncidenciaDTO& incidencia);
    ResultadoDTO listarPorEstado(const string& estado, vector<IncidenciaDTO>& lista);

    ResultadoDTO resolver(int idIncidencia);
    ResultadoDTO reabrir(int idIncidencia);
};

#endif