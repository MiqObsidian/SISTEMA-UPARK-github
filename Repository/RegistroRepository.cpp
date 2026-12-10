#include "RegistroRepository.h"
#include "../Database/Sentencia.h"

using namespace std;

// Columnas comunes de las consultas de registros (13 columnas)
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
    "CONVERT(VARCHAR(10), CASE "
    "WHEN ISNULL(r.FechaHora_Salida, SYSDATETIME()) < r.FechaHora_Entrada THEN 0 "
    "ELSE DATEDIFF(MINUTE, r.FechaHora_Entrada, "
    "ISNULL(r.FechaHora_Salida, SYSDATETIME())) END), "
    "ISNULL(z.Nombre_Zona, ''), "
    "COALESCE(e.Num_Boleta, d.Num_Empleado, '') "
    "FROM Registros r "
    "INNER JOIN Vehiculo v ON r.Vehiculo_Id = v.Id_Vehiculo "
    "INNER JOIN Beneficiario b ON r.Beneficiario_Id = b.Id_Beneficiario "
    "INNER JOIN CuentaPerfil cp ON b.Id_Beneficiario = cp.id_cuenta "
    "LEFT JOIN Cajones c ON b.Cajon_Id = c.Id_Cajon "
    "LEFT JOIN Zonas z ON c.Zona_Id = z.Id_Zona "
    "LEFT JOIN Estudiante e ON b.Id_Beneficiario = e.Id_Beneficiario "
    "LEFT JOIN DocenteProfesor d ON b.Id_Beneficiario = d.Id_Beneficiario ";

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
    r.zona               = consulta.leerTexto(12);
    r.identificadorBeneficiario = consulta.leerTexto(13);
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

vector<HistorialDTO> RegistroRepository::obtenerHistorial(
    const string& fecha, const string& zona, const string& operador, const string& turno) {
    vector<HistorialDTO> historial;
    ultimoError.clear();

    if (!conexion.estaConectado()) {
        ultimoError = "No existe una conexion activa con la base de datos.";
        return historial;
    }

    string sql =
        "SELECT "
        "ISNULL(cp.nombre + ' ' + cp.apellido, ''), "
        "COALESCE(e.Num_Boleta, d.Num_Empleado, ''), "
        "ISNULL(v.Placas, ''), "
        "CONVERT(VARCHAR(5), r.FechaHora_Entrada, 108), "
        "ISNULL(CONVERT(VARCHAR(5), r.FechaHora_Salida, 108), ''), "
        "CONVERT(VARCHAR(10), r.FechaHora_Entrada, 103) "
        "FROM Registros r "
        "INNER JOIN Vehiculo v ON r.Vehiculo_Id = v.Id_Vehiculo "
        "INNER JOIN Beneficiario b ON r.Beneficiario_Id = b.Id_Beneficiario "
        "INNER JOIN CuentaPerfil cp ON b.Id_Beneficiario = cp.id_cuenta "
        "LEFT JOIN Estudiante e ON b.Id_Beneficiario = e.Id_Beneficiario "
        "LEFT JOIN DocenteProfesor d ON b.Id_Beneficiario = d.Id_Beneficiario "
        "LEFT JOIN Cajones c ON b.Cajon_Id = c.Id_Cajon "
        "LEFT JOIN Zonas z ON c.Zona_Id = z.Id_Zona "
        "LEFT JOIN Operador o ON r.Operador_Id = o.Id_Operador "
        "LEFT JOIN CuentaPerfil cop ON o.Id_Operador = cop.id_cuenta "
        "WHERE CAST(r.FechaHora_Entrada AS DATE) = CONVERT(DATE, ?, 23) ";

    vector<string> parametros;
    parametros.push_back(fecha);
    if (!zona.empty()) {
        sql += "AND z.Nombre_Zona = ? ";
        parametros.push_back(zona);
    }
    if (!operador.empty()) {
        sql += "AND LTRIM(RTRIM(ISNULL(cop.nombre, '') + ' ' + ISNULL(cop.apellido, ''))) = ? ";
        parametros.push_back(operador);
    }
    if (!turno.empty()) {
        sql += "AND o.Turno = ? ";
        parametros.push_back(turno);
    }
    sql += "ORDER BY r.FechaHora_Entrada DESC, r.Id_Registro DESC";

    Sentencia consulta(conexion);
    if (!consulta.preparar(sql)) {
        ultimoError = consulta.getUltimoError();
        return historial;
    }
    for (size_t i = 0; i < parametros.size(); ++i) {
        consulta.bindTexto(static_cast<int>(i + 1), parametros[i]);
    }
    if (!consulta.ejecutar()) {
        ultimoError = consulta.getUltimoError();
        return historial;
    }

    while (consulta.siguiente()) {
        HistorialDTO fila;
        fila.nombreBeneficiario = consulta.leerTexto(1);
        fila.identificadorInstitucional = consulta.leerTexto(2);
        fila.placa = consulta.leerTexto(3);
        fila.horaEntrada = consulta.leerTexto(4);
        fila.horaSalida = consulta.leerTexto(5);
        fila.fecha = consulta.leerTexto(6);
        historial.push_back(fila);
    }
    return historial;
}

bool RegistroRepository::obtenerOpcionesHistorial(
    vector<string>& zonas, vector<string>& operadores, vector<string>& turnos) {
    ultimoError.clear();
    zonas.clear();
    operadores.clear();
    turnos.clear();

    if (!conexion.estaConectado()) {
        ultimoError = "No existe una conexion activa con la base de datos.";
        return false;
    }

    const auto cargarOpciones = [this](const string& sql, vector<string>& opciones) {
        Sentencia consulta(conexion);
        if (!consulta.preparar(sql)) {
            ultimoError = consulta.getUltimoError();
            return false;
        }
        if (!consulta.ejecutar()) {
            ultimoError = consulta.getUltimoError();
            return false;
        }
        while (consulta.siguiente()) {
            opciones.push_back(consulta.leerTexto(1));
        }
        return true;
    };

    const string joins =
        "FROM Registros r "
        "LEFT JOIN Operador o ON r.Operador_Id = o.Id_Operador "
        "LEFT JOIN CuentaPerfil cop ON o.Id_Operador = cop.id_cuenta "
        "LEFT JOIN Vehiculo v ON r.Vehiculo_Id = v.Id_Vehiculo "
        "LEFT JOIN Beneficiario b ON r.Beneficiario_Id = b.Id_Beneficiario "
        "LEFT JOIN Cajones c ON b.Cajon_Id = c.Id_Cajon "
        "LEFT JOIN Zonas z ON c.Zona_Id = z.Id_Zona ";

    if (!cargarOpciones(
            "SELECT DISTINCT z.Nombre_Zona " + joins +
            "WHERE z.Nombre_Zona IS NOT NULL AND z.Nombre_Zona <> '' "
            "ORDER BY z.Nombre_Zona", zonas)) {
        return false;
    }
    if (!cargarOpciones(
            "SELECT DISTINCT LTRIM(RTRIM(ISNULL(cop.nombre, '') + ' ' + ISNULL(cop.apellido, ''))) AS Operador "
            + joins +
            "WHERE cop.id_cuenta IS NOT NULL "
            "ORDER BY Operador",
            operadores)) {
        return false;
    }
    if (!cargarOpciones(
            "SELECT DISTINCT o.Turno " + joins +
            "WHERE o.Turno IS NOT NULL AND o.Turno <> '' "
            "ORDER BY o.Turno", turnos)) {
        return false;
    }
    return true;
}

vector<MovimientoDTO> RegistroRepository::obtenerUltimosMovimientos() {
    return obtenerUltimosMovimientos(10);
}

bool RegistroRepository::obtenerConteosDeHoy(int& entradas, int& salidas) {
    return contarMovimientosHoy(entradas, salidas);
}

// Ultimos movimientos: cada estancia aporta una entrada y, si ya salio, una salida
vector<MovimientoDTO> RegistroRepository::obtenerUltimosMovimientos(int limite) {

    vector<MovimientoDTO> movimientos;
    ultimoError.clear();

    if (!conexion.estaConectado()) {
        ultimoError = "No existe una conexion activa con la base de datos.";
        return movimientos;
    }

    if (limite < 1) {
        limite = 1;
    }
    if (limite > 100) {
        limite = 100;
    }

    Sentencia consulta(conexion);

    // "limite" es un entero ya validado: se escribe directo en la consulta
    const string sql =
        "SELECT TOP " + to_string(limite) + " "
        "CONVERT(VARCHAR(10), m.Id_Registro), m.Placas, m.Beneficiario, m.Movimiento, "
        "CONVERT(VARCHAR(19), m.Momento, 120), m.Cajon "
        "FROM ("
        "SELECT r.Id_Registro, v.Placas, cp.nombre + ' ' + cp.apellido AS Beneficiario, "
        "'Entrada' AS Movimiento, r.FechaHora_Entrada AS Momento, "
        "ISNULL(CONVERT(VARCHAR(10), c.Num_cajon), '') AS Cajon "
        "FROM Registros r "
        "INNER JOIN Vehiculo v ON r.Vehiculo_Id = v.Id_Vehiculo "
        "INNER JOIN Beneficiario b ON r.Beneficiario_Id = b.Id_Beneficiario "
        "INNER JOIN CuentaPerfil cp ON b.Id_Beneficiario = cp.id_cuenta "
        "LEFT JOIN Cajones c ON b.Cajon_Id = c.Id_Cajon "
        "UNION ALL "
        "SELECT r.Id_Registro, v.Placas, cp.nombre + ' ' + cp.apellido, "
        "'Salida', r.FechaHora_Salida, "
        "ISNULL(CONVERT(VARCHAR(10), c.Num_cajon), '') "
        "FROM Registros r "
        "INNER JOIN Vehiculo v ON r.Vehiculo_Id = v.Id_Vehiculo "
        "INNER JOIN Beneficiario b ON r.Beneficiario_Id = b.Id_Beneficiario "
        "INNER JOIN CuentaPerfil cp ON b.Id_Beneficiario = cp.id_cuenta "
        "LEFT JOIN Cajones c ON b.Cajon_Id = c.Id_Cajon "
        "WHERE r.FechaHora_Salida IS NOT NULL"
        ") m "
        "ORDER BY m.Momento DESC, m.Id_Registro DESC";

    if (!consulta.preparar(sql)) {
        ultimoError = consulta.getUltimoError();
        return movimientos;
    }

    if (!consulta.ejecutar()) {
        ultimoError = consulta.getUltimoError();
        return movimientos;
    }

    while (consulta.siguiente()) {
        MovimientoDTO m;
        m.idRegistro         = consulta.leerTexto(1);
        m.placa              = consulta.leerTexto(2);
        m.nombreBeneficiario = consulta.leerTexto(3);
        m.tipoMovimiento     = consulta.leerTexto(4);
        m.fechaHora          = consulta.leerTexto(5);
        m.numCajon           = consulta.leerTexto(6);
        movimientos.push_back(m);
    }

    return movimientos;
}

// Entradas y salidas registradas hoy
bool RegistroRepository::contarMovimientosHoy(int& entradas, int& salidas) {

    ultimoError.clear();
    entradas = 0;
    salidas = 0;

    if (!conexion.estaConectado()) {
        ultimoError = "No existe una conexion activa con la base de datos.";
        return false;
    }

    Sentencia consulta(conexion);

    const string sql =
        "SELECT "
        "(SELECT COUNT(*) FROM Registros "
        "WHERE CAST(FechaHora_Entrada AS DATE) = CAST(SYSDATETIME() AS DATE)), "
        "(SELECT COUNT(*) FROM Registros "
        "WHERE FechaHora_Salida IS NOT NULL "
        "AND CAST(FechaHora_Salida AS DATE) = CAST(SYSDATETIME() AS DATE))";

    if (!consulta.preparar(sql)) {
        ultimoError = consulta.getUltimoError();
        return false;
    }

    if (!consulta.ejecutar() || !consulta.siguiente()) {
        ultimoError = consulta.getUltimoError();
        return false;
    }

    entradas = consulta.leerEntero(1);
    salidas = consulta.leerEntero(2);
    return true;
}

// Obtener el ultimo error del repositorio.
string RegistroRepository::getUltimoError() const {
    return ultimoError;
}