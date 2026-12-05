#ifndef BENEFICIARIO_REPOSITORY_H
#define BENEFICIARIO_REPOSITORY_H

#include <vector>
#include <string>

#include "../Database/ConexionBD.h"
#include "../DTO/BeneficiarioDTO.h"

using std::vector;
using std::string;

class BeneficiarioRepository {
private:
    ConexionBD& conexion;
    string ultimoError;

public:
    // Constructor
    /*
    explicit -> Impide que un constructor que recibe un solo argumento puede ser usado por 
                el compilador de forma automática para convertir un tipo en otro.
    */
    explicit BeneficiarioRepository(ConexionBD& conexion);

    // Consultar todos los beneficiarios
    vector<BeneficiarioDTO> obtenerTodos();

    // Buscar por boleta o numero de empleado.
    // Devuelve true si lo encontro (y llena "resultado"); false si no existe o hubo error.
    bool buscarPorIdentificador(const string& identificador, BeneficiarioDTO& resultado);

    // Insertar un beneficiario (Estudiante o Docente). Devuelve el id generado.
    bool insertar(const BeneficiarioDTO& beneficiario, int& idGenerado);

    // Actualizar datos basicos de un beneficiario existente (por idBeneficiario).
    bool actualizar(const BeneficiarioDTO& beneficiario);

    // Consultar el último error
    string getUltimoError() const;
};

#endif