#ifndef CAJON_REPOSITORY_H
#define CAJON_REPOSITORY_H

#include <vector>
#include <string>

#include "../Database/ConexionBD.h"
#include "../DTO/CajonDTO.h"
#include "../DTO/ZonaDTO.h"

using std::vector;
using std::string;

class CajonRepository {
private:
    ConexionBD& conexion;
    string ultimoError;

    // Lee las columnas seleccionadas de un cajón desde una sentencia ejecutada
    // (se define en el .cpp, no hace falta declarar Sentencia aqui).

public:
    // Constructor
    explicit CajonRepository(ConexionBD& conexion);

    // Buscar un cajon por su id
    bool buscarPorId(int idCajon, CajonDTO& resultado);

    // Buscar un cajon por su numero y nombre de zona
    bool buscarPorNumeroYZona(int numCajon, const string& zona, CajonDTO& resultado);

    // Cambiar el estado: "Libre", "Ocupado" o "Deshabilitado"
    bool cambiarEstado(int idCajon, const string& nuevoEstado);

    // Listar cajones por estado
    vector<CajonDTO> listarPorEstado(const string& estado);

    // Listar todos los cajones, sin filtrar por estado
    vector<CajonDTO> listarTodos();

    // Listar zonas y capacidad configurada, incluidas las que aún no tienen cajones
    vector<ZonaDTO> listarZonas();

    // Agregar un cajón al final de la numeración de su zona
    bool agregarCajon(const string& zona, const string& seccion, int fila,
                      int idAdmin, int& numero);

    // Cambiar la ubicación lógica de un cajón
    bool cambiarUbicacion(int idCajon, const string& seccion, int fila);

    // Indica si hay un vehiculo dentro asociado a este cajon (el de su beneficiario)
    bool hayVehiculoDentro(int idCajon, bool& dentro);

    // Consultar el último error
    string getUltimoError() const;
};

#endif