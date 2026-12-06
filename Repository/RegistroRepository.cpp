#include "RegistroRepository.h"
#include "../Database/Sentencia.h"

using namespace std;

// Columnas comunes de las consultas de registros (11 columnas)
static const string SELECT_REGISTRO =
    "SELECT "
    "CONVERT(VARCHAR(10), r.Id_Registro), "
    "CONVERT(VARCHAR(10), r.Vehiculo_Id), "
    "CONVERT(VARCHAR(10), r.Beneficiario_Id), "
    "ISNULL(CONVERT(VARCHAR(10), r.Operador_Id), ''), "
    "ISNULL(v.Placas, ''), "
    "cp.nombre + ' ' + cp.apellido, "
    "ISNULL(CONVERT(VARCHAR(10), c.Num_cajon), ''), "
    "CONVERT(VARCHAR(19), r.FechaHora_Entrada, 120), "
    "ISNULL(CONVERT(VARCHAR(19), r.FechaHora_Salida, 120), ''), "
    "CONVERT(VARCHAR(1), ISNULL(r.Solicitud_Salida, 0)), "
    "CONVERT(VARCHAR(10), DATEDIFF(MINUTE, r.FechaHora_Entrada, "
    "ISNULL(r.FechaHora_Salida, SYSDATETIME()))) "
    "FROM Registros r "
    "INNER JOIN Vehiculo v ON r.Vehiculo_Id = v.Id_Vehiculo "
    "INNER JOIN Beneficiario b ON r.Beneficiario_Id = b.Id_Beneficiario "
    "INNER JOIN CuentaPerfil cp ON b.Id_Beneficiario = cp.id_cuenta "
    "LEFT JOIN Cajones c ON b.Cajon_Id = c.Id_Cajon ";

// Llena un RegistroDTO con la fila actual de la sentencia
static RegistroDTO leerRegistro(Sentencia& consulta) {
    RegistroDTO r;
    r.idRegistro         = consulta.leerTexto(1);
    r.idVehiculo         = consulta.leerTexto(2);
    r.idBeneficiario     = consulta.leerTexto(3);
    r.idOperador         = consulta.leerTexto(4);
    r.placa              = consulta.leerTexto(5);
    r.nombreBeneficiario = consulta.leerTexto(6);
    r.numCajon           = consulta.leerTexto(7);
    r.fechaHoraEntrada   = consulta.leerTexto(8);
    r.fechaHoraSalida    = consulta.leerTexto(9);
    r.solicitudSalida    = consulta.leerTexto(10);
    r.tiempoMinutos      = consulta.leerTexto(11);
    return r;
}

// Constructor
RegistroRepository::RegistroRepository(ConexionBD& conexion)
    : conexion(conexion) {
}

// Registrar la entrada de un vehiculo
bool RegistroRepository::registrarEntrada(int idVehiculo, int idOperador, int& idRegistro) {

    ultimoError.clear();

    if (!conexion.estaConectado()) {
        ultimoError = "No existe una conexion activa con la base de datos.";
        return false;
    }

    Sentencia consulta(conexion);

    // UPDLOCK sobre el beneficiario: dos entradas simultaneas del mismo
    // beneficiario no pueden pasar la validacion al mismo tiempo.
    const string sql =
        "SET NOCOUNT ON; "
        "SET XACT_ABORT ON; "
        "BEGIN TRAN; "
        "DECLARE @veh INT = ?; "                                                    // 1
        "DECLARE @ben INT = (SELECT Beneficiario_Id FROM Vehiculo "
        "WHERE Id_Vehiculo = @veh); "
        "IF @ben IS NULL THROW 50010, 'El vehiculo no existe.', 1; "
        "IF NOT EXISTS (SELECT 1 FROM Beneficiario WITH (UPDLOCK) "
        "WHERE Id_Beneficiario = @ben) "
        "THROW 50011, 'El beneficiario no existe.', 1; "
        "IF EXISTS (SELECT 1 FROM Registros "
        "WHERE Beneficiario_Id = @ben AND FechaHora_Salida IS NULL) "
        "THROW 50012, 'El beneficiario ya tiene un vehiculo dentro.', 1; "
        "IF EXISTS (SELECT 1 FROM Beneficiario b "
        "INNER JOIN Cajones c ON b.Cajon_Id = c.Id_Cajon "
        "WHERE b.Id_Beneficiario = @ben AND c.Estado = 'Deshabilitado') "
        "THROW 50013, 'El cajon asignado esta deshabilitado.', 1; "
        "INSERT INTO Registros (FechaHora_Entrada, Solicitud_Salida, "
        "Beneficiario_Id, Operador_Id, Vehiculo_Id) "
        "VALUES (SYSDATETIME(), 0, @ben, ?, @veh); "                                // 2
        "DECLARE @id INT = SCOPE_IDENTITY(); "
        "UPDATE c SET c.Estado = 'Ocupado' FROM Cajones c "
        "INNER JOIN Beneficiario b ON b.Cajon_Id = c.Id_Cajon "
        "WHERE b.Id_Beneficiario = @ben; "
        "COMMIT; "
        "SELECT @id;";

    if (!consulta.preparar(sql)) {
        ultimoError = consulta.getUltimoError();
        return false;
    }

    consulta.bindEntero(1, idVehiculo);
    consulta.bindEntero(2, idOperador);

    if (!consulta.ejecutar()) {
        ultimoError = consulta.getUltimoError();
        return false;
    }

    if (!consulta.siguiente()) {
        ultimoError = "No se pudo obtener el id generado.";
        return false;
    }

    idRegistro = consulta.leerEntero(1);
    return true;
}

// Marcar que el beneficiario solicito su salida
bool RegistroRepository::solicitarSalida(int idRegistro) {

    ultimoError.clear();

    if (!conexion.estaConectado()) {
        ultimoError = "No existe una conexion activa con la base de datos.";
        return false;
    }

    Sentencia consulta(conexion);

    const string sql =
        "SET NOCOUNT ON; "
        "UPDATE Registros SET Solicitud_Salida = 1 "
        "WHERE Id_Registro = ? AND FechaHora_Salida IS NULL; "
        "SELECT @@ROWCOUNT;";

    if (!consulta.preparar(sql)) {
        ultimoError = consulta.getUltimoError();
        return false;
    }

    consulta.bindEntero(1, idRegistro);

    if (!consulta.ejecutar()) {
        ultimoError = consulta.getUltimoError();
        return false;
    }

    if (!consulta.siguiente() || consulta.leerEntero(1) == 0) {
        ultimoError = "No existe un registro abierto con ese id.";
        return false;
    }

    return true;
}

// Confirmar la salida: registra la hora y libera el cajon
bool RegistroRepository::registrarSalida(int idRegistro) {

    ultimoError.clear();

    if (!conexion.estaConectado()) {
        ultimoError = "No existe una conexion activa con la base de datos.";
        return false;
    }

    Sentencia consulta(conexion);

    // El cajon solo pasa a Libre si estaba Ocupado: un cajon que el admin
    // deshabilito mientras el vehiculo estaba dentro se queda Deshabilitado.
    const string sql =
        "SET NOCOUNT ON; "
        "SET XACT_ABORT ON; "
        "BEGIN TRAN; "
        "DECLARE @reg INT = ?; "                                                    // 1
        "DECLARE @ben INT = (SELECT Beneficiario_Id FROM Registros WITH (UPDLOCK) "
        "WHERE Id_Registro = @reg AND FechaHora_Salida IS NULL); "
        "IF @ben IS NULL THROW 50014, 'No existe un registro abierto con ese id.', 1; "
        "UPDATE Registros SET FechaHora_Salida = SYSDATETIME() "
        "WHERE Id_Registro = @reg; "
        "UPDATE c SET c.Estado = 'Libre' FROM Cajones c "
        "INNER JOIN Beneficiario b ON b.Cajon_Id = c.Id_Cajon "
        "WHERE b.Id_Beneficiario = @ben AND c.Estado = 'Ocupado'; "
        "COMMIT; "
        "SELECT 1;";

    if (!consulta.preparar(sql)) {
        ultimoError = consulta.getUltimoError();
        return false;
    }

    consulta.bindEntero(1, idRegistro);

    if (!consulta.ejecutar()) {
        ultimoError = consulta.getUltimoError();
        return false;
    }

    return true;
}

// Vehiculos que estan dentro ahora
vector<RegistroDTO> RegistroRepository::obtenerVehiculosDentro() {

    vector<RegistroDTO> registros;
    ultimoError.clear();

    if (!conexion.estaConectado()) {
        ultimoError = "No existe una conexion activa con la base de datos.";
        return registros;
    }

    Sentencia consulta(conexion);

    if (!consulta.preparar(SELECT_REGISTRO +
        "WHERE r.FechaHora_Salida IS NULL ORDER BY r.FechaHora_Entrada")) {
        ultimoError = consulta.getUltimoError();
        return registros;
    }

    if (!consulta.ejecutar()) {
        ultimoError = consulta.getUltimoError();
        return registros;
    }

    while (consulta.siguiente()) {
        registros.push_back(leerRegistro(consulta));
    }

    return registros;
}

// Historial de un beneficiario
vector<RegistroDTO> RegistroRepository::obtenerHistorialPorBeneficiario(int idBeneficiario) {

    vector<RegistroDTO> registros;
    ultimoError.clear();

    if (!conexion.estaConectado()) {
        ultimoError = "No existe una conexion activa con la base de datos.";
        return registros;
    }

    Sentencia consulta(conexion);

    if (!consulta.preparar(SELECT_REGISTRO +
        "WHERE r.Beneficiario_Id = ? ORDER BY r.FechaHora_Entrada DESC")) {
        ultimoError = consulta.getUltimoError();
        return registros;
    }

    consulta.bindEntero(1, idBeneficiario);

    if (!consulta.ejecutar()) {
        ultimoError = consulta.getUltimoError();
        return registros;
    }

    while (consulta.siguiente()) {
        registros.push_back(leerRegistro(consulta));
    }

    return registros;
}

// Obtener el ultimo error del repositorio.
string RegistroRepository::getUltimoError() const {
    return ultimoError;
}