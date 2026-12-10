#ifndef INCIDENCIA_REPOSITORY_H
#define INCIDENCIA_REPOSITORY_H

#include <vector>
#include <string>

#include "../Database/ConexionBD.h"
#include "../DTO/IncidenciaDTO.h"

using std::vector;
using std::string;

class IncidenciaRepository {
private:
    ConexionBD& conexion;
    string ultimoError;

public:
    // Constructor
    explicit IncidenciaRepository(ConexionBD& conexion);

    // Registrar una incidencia (nace "Abierta"). Devuelve el id generado.
    bool registrar(const IncidenciaDTO& incidencia, int& idGenerado);

    // Buscar una incidencia por id
    bool buscarPorId(int idIncidencia, IncidenciaDTO& resultado);

    // Listar incidencias por estado: "Abierta" o "Resuelta"
    vector<IncidenciaDTO> listarPorEstado(const string& estado);

    // Cambiar el estado: "Abierta" o "Resuelta"
    bool cambiarEstado(int idIncidencia, const string& nuevoEstado);

    // Consultar el último error
    string getUltimoError() const;
};

#endif