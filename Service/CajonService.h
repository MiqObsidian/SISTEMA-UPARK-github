#ifndef CAJON_SERVICE_H
#define CAJON_SERVICE_H

#include <string>
#include <vector>

#include "../DTO/ResultadoDTO.h"
#include "../DTO/CajonDTO.h"
#include "../Repository/CajonRepository.h"

using std::string;
using std::vector;

class CajonService {
private:
    CajonRepository& cajones;

public:
    // Constructor
    explicit CajonService(CajonRepository& cajones);

    // Consultar un cajon por numero y zona
    ResultadoDTO consultar(int numCajon, const string& zona, CajonDTO& cajon);

    // Listar cajones por estado: Libre, Ocupado o Deshabilitado
    ResultadoDTO listarPorEstado(const string& estado, vector<CajonDTO>& lista);

    // El admin deshabilita o habilita un cajon (nuevoEstado: Deshabilitado o Libre)
    ResultadoDTO cambiarEstado(int numCajon, const string& zona, const string& nuevoEstado);

    // Cantidad de cajones por estado
    ResultadoDTO resumen(int& libres, int& ocupados, int& deshabilitados);
};

#endif