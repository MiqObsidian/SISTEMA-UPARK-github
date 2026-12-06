#include "CuentaRepository.h"
#include "../Database/Sentencia.h"

using namespace std;

// Constructor
CuentaRepository::CuentaRepository(ConexionBD& conexion)
    : conexion(conexion) {
}

// Buscar una cuenta de Admin u Operador por usuario
bool CuentaRepository::buscarPorUsuario(const string& usuario, CuentaDTO& resultado) {

    ultimoError.clear();

    if (!conexion.estaConectado()) {
        ultimoError = "No existe una conexion activa con la base de datos.";
        return false;
    }

    Sentencia consulta(conexion);

    // Solo devuelve cuentas que esten en Administradores u Operador.
    const string sql =
        "SELECT "
        "CONVERT(VARCHAR(10), cp.id_cuenta), "
        "ISNULL(cp.Usuario, ''), "
        "ISNULL(cp.Contrasena_Hash, ''), "
        "ISNULL(cp.estado, ''), "
        "ISNULL(cp.nombre, ''), "
        "ISNULL(cp.apellido, ''), "
        "ISNULL(cp.correo, ''), "
        "ISNULL(cp.telefono, ''), "
        "ISNULL(cp.tipo_cuenta, ''), "
        "CASE WHEN a.Id_Admin IS NOT NULL THEN 'Admin' ELSE 'Operador' END, "
        "ISNULL(a.Nivel_Acceso, ''), "
        "ISNULL(o.Turno, '') "
        "FROM CuentaPerfil cp "
        "LEFT JOIN Administradores a ON cp.id_cuenta = a.Id_Admin "
        "LEFT JOIN Operador o ON cp.id_cuenta = o.Id_Operador "
        "WHERE cp.Usuario = ? "
        "AND (a.Id_Admin IS NOT NULL OR o.Id_Operador IS NOT NULL)";

    if (!consulta.preparar(sql)) {
        ultimoError = consulta.getUltimoError();
        return false;
    }

    consulta.bindTexto(1, usuario);

    if (!consulta.ejecutar()) {
        ultimoError = consulta.getUltimoError();
        return false;
    }

    if (!consulta.siguiente()) {
        ultimoError = "No existe una cuenta con ese usuario.";
        return false;
    }

    resultado.idCuenta       = consulta.leerTexto(1);
    resultado.usuario        = consulta.leerTexto(2);
    resultado.contrasenaHash = consulta.leerTexto(3);
    resultado.estado         = consulta.leerTexto(4);
    resultado.nombre         = consulta.leerTexto(5);
    resultado.apellido       = consulta.leerTexto(6);
    resultado.correo         = consulta.leerTexto(7);
    resultado.telefono       = consulta.leerTexto(8);
    resultado.tipoCuenta     = consulta.leerTexto(9);
    resultado.rol            = consulta.leerTexto(10);
    resultado.nivelAcceso    = consulta.leerTexto(11);
    resultado.turno          = consulta.leerTexto(12);

    return true;
}

// Guardar un nuevo hash de contrasena
bool CuentaRepository::actualizarContrasenaHash(int idCuenta, const string& nuevoHash) {

    ultimoError.clear();

    if (!conexion.estaConectado()) {
        ultimoError = "No existe una conexion activa con la base de datos.";
        return false;
    }

    Sentencia consulta(conexion);

    const string sql =
        "SET NOCOUNT ON; "
        "UPDATE CuentaPerfil SET Contrasena_Hash = ? WHERE id_cuenta = ?; "
        "SELECT @@ROWCOUNT;";

    if (!consulta.preparar(sql)) {
        ultimoError = consulta.getUltimoError();
        return false;
    }

    consulta.bindTexto(1, nuevoHash);
    consulta.bindEntero(2, idCuenta);

    if (!consulta.ejecutar()) {
        ultimoError = consulta.getUltimoError();
        return false;
    }

    if (!consulta.siguiente() || consulta.leerEntero(1) == 0) {
        ultimoError = "No existe una cuenta con ese id.";
        return false;
    }

    return true;
}

// Obtener el ultimo error del repositorio.
string CuentaRepository::getUltimoError() const {
    return ultimoError;
}