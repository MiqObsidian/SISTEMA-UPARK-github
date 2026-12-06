#ifndef CUENTA_REPOSITORY_H
#define CUENTA_REPOSITORY_H

#include <string>

#include "../Database/ConexionBD.h"
#include "../DTO/CuentaDTO.h"

using std::string;

class CuentaRepository {
private:
    ConexionBD& conexion;
    string ultimoError;

public:
    // Constructor
    explicit CuentaRepository(ConexionBD& conexion);

    // Buscar una cuenta de Admin u Operador por su nombre de usuario
    bool buscarPorUsuario(const string& usuario, CuentaDTO& resultado);

    // Guardar un nuevo hash de contrasena para una cuenta
    bool actualizarContrasenaHash(int idCuenta, const string& nuevoHash);

    // Consultar el último error
    string getUltimoError() const;
};

#endif