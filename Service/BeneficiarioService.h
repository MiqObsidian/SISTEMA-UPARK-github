#ifndef BENEFICIARIO_SERVICE_H
#define BENEFICIARIO_SERVICE_H

#include <string>
#include <vector>

#include "../DTO/ResultadoDTO.h"
#include "../DTO/BeneficiarioDTO.h"
#include "../Repository/BeneficiarioRepository.h"
#include "../Repository/RegistroRepository.h"

using std::string;
using std::vector;

class BeneficiarioService {
private:
    BeneficiarioRepository& beneficiarios;
    RegistroRepository& registros;

    // Validan los datos. Devuelven "" si todo esta bien, o el mensaje de error.
    static string validarPersona(const BeneficiarioDTO& datos);
    static string validarPeriodo(const string& periodo, const string& inicio, const string& fin);
    ResultadoDTO registrarInterno(BeneficiarioDTO datos, const string& contrasena, bool requiereContrasena);

    // Base de darDeBaja y reactivar
    ResultadoDTO cambiarEstado(const string& identificador, const string& nuevoEstado);

public:
    // Constructor
    BeneficiarioService(BeneficiarioRepository& beneficiarios, RegistroRepository& registros);

    // Alta de un beneficiario (Estudiante o Docente)
    ResultadoDTO registrar(BeneficiarioDTO datos);
    ResultadoDTO registrar(BeneficiarioDTO datos, const string& contrasena);

    // Actualizar datos personales (usa idBeneficiario; "estado" es obligatorio)
    ResultadoDTO actualizar(BeneficiarioDTO datos);

    // Renovar el periodo de autorizacion (nuevo semestre)
    ResultadoDTO renovarPeriodo(const string& identificador, const string& periodo,
                                const string& inicio, const string& fin);
    

    // Cambiar el cajon asignado (por ejemplo, tras el sorteo de un nuevo semestre)
    ResultadoDTO cambiarCajon(const string& identificador, int numCajon, const string& zona);
    
    // Baja y reactivacion
    ResultadoDTO darDeBaja(const string& identificador);
    ResultadoDTO reactivar(const string& identificador);

    // Consultas
    ResultadoDTO consultar(const string& identificador, BeneficiarioDTO& beneficiario);
    ResultadoDTO periodoVigente(const string& identificador, bool& vigente);
    ResultadoDTO listar(vector<BeneficiarioDTO>& lista);
};

#endif