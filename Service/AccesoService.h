#ifndef ACCESO_SERVICE_H
#define ACCESO_SERVICE_H

#include <string>
#include <vector>

#include "../DTO/ResultadoDTO.h"
#include "../DTO/RegistroDTO.h"
#include "../DTO/MovimientoDTO.h"
#include "../DTO/HistorialDTO.h"
#include "../Repository/BeneficiarioRepository.h"
#include "../Repository/VehiculoRepository.h"
#include "../Repository/RegistroRepository.h"


using std::string;
using std::vector;

class AccesoService {
private:
    BeneficiarioRepository& beneficiarios;
    VehiculoRepository& vehiculos;
    RegistroRepository& registros;

    // Quita el prefijo tecnico de ODBC: deja solo el mensaje legible
    static string limpiarError(const string& error);

    // Busca el registro abierto (vehiculo dentro) de un beneficiario
    bool buscarRegistroAbierto(int idBeneficiario, RegistroDTO& registro, string& error);

public:
    // Constructor
    AccesoService(BeneficiarioRepository& beneficiarios,
                  VehiculoRepository& vehiculos,
                  RegistroRepository& registros);

    // El operador registra la entrada con boleta/empleado y placa
    ResultadoDTO registrarEntrada(const string& identificador, const string& placa, int idOperador);

    // El beneficiario avisa que se va a retirar
    ResultadoDTO solicitarSalida(const string& identificador);

    // El operador confirma la salida (requiere solicitud previa)
    ResultadoDTO confirmarSalida(const string& identificador);

    // Vehiculos que estan dentro ahora
    ResultadoDTO consultarVehiculosDentro(vector<RegistroDTO>& lista);

    // Historial de entradas y salidas de un beneficiario
    ResultadoDTO consultarHistorial(const string& identificador, vector<RegistroDTO>& lista);
    ResultadoDTO consultarHistorialPorFiltros(const string& fecha, const string& zona,
                                              const string& operador, const string& turno,
                                              vector<HistorialDTO>& lista);
    ResultadoDTO consultarOpcionesHistorial(vector<string>& zonas, vector<string>& operadores,
                                            vector<string>& turnos);

    // Datos operativos para el dashboard
    ResultadoDTO consultarUltimosMovimientos(vector<MovimientoDTO>& lista);
    ResultadoDTO consultarConteosDeHoy(int& entradas, int& salidas);
};

#endif