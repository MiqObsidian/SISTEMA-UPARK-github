#include "BeneficiarioRepository.h"
#include "../Database/Sentencia.h"

#include <sql.h>
#include <sqlext.h>
#include <iostream>

using namespace std;

// Constructor
BeneficiarioRepository::BeneficiarioRepository(ConexionBD& conexion)
    : conexion(conexion) {
}

// Obtener todos los beneficiarios
vector<BeneficiarioDTO> BeneficiarioRepository::obtenerTodos() {

    vector<BeneficiarioDTO> beneficiarios;

    // Limpiar el error de una llamada anterior.
    ultimoError.clear();

    // Verificar que exista una conexion activa.
    if (!conexion.estaConectado()) {
        ultimoError = "No existe una conexion activa con la base de datos.";
        cerr << ultimoError << endl;
        return beneficiarios;
    }

    SQLHSTMT sentencia = SQL_NULL_HSTMT;

    // Crear una sentencia SQL.
    SQLRETURN resultado = SQLAllocHandle(
        SQL_HANDLE_STMT,
        conexion.getHandle(),
        &sentencia
    );

    if (!SQL_SUCCEEDED(resultado)) {
        ultimoError = "Error al crear la sentencia SQL.";
        cerr << ultimoError << endl;
        return beneficiarios;
    }

    // Consulta SQL para obtener todos los beneficiarios.
        const SQLCHAR consulta[] =
        "SELECT "
        "b.Id_Beneficiario, "
        "cp.estado, "
        "CONVERT(VARCHAR(10), cp.fecha_creacion, 120), "
        "cp.correo, "
        "cp.telefono, "
        "cp.nombre, "
        "cp.apellido, "
        "b.Periodo, "
        "ISNULL(CONVERT(VARCHAR(20), c.Num_cajon), ''), "
        "ISNULL(z.Nombre_Zona, ''), "
        "b.Tipo_Beneficiario, "
        "COALESCE(e.Num_Boleta, d.Num_Empleado, ''), "
        "CONVERT(VARCHAR(10), b.Periodo_Inicio, 120), "
        "CONVERT(VARCHAR(10), b.Periodo_Fin, 120) "
        "FROM Beneficiario b "
        "INNER JOIN CuentaPerfil cp "
        "ON b.Id_Beneficiario = cp.id_cuenta "
        "LEFT JOIN Cajones c "
        "ON b.Cajon_Id = c.Id_Cajon "
        "LEFT JOIN Zonas z "
        "ON c.Zona_Id = z.Id_Zona "
        "LEFT JOIN Estudiante e "
        "ON b.Id_Beneficiario = e.Id_Beneficiario "
        "LEFT JOIN DocenteProfesor d "
        "ON b.Id_Beneficiario = d.Id_Beneficiario";

    // Ejecutar la consulta.
    resultado = SQLExecDirect(
        sentencia,
        const_cast<SQLCHAR*>(consulta),
        SQL_NTS
    );

    if (!SQL_SUCCEEDED(resultado)) {

        ultimoError = "Error al ejecutar la consulta SQL.";
        cerr << ultimoError << endl;

        SQLCHAR estado[SQL_SQLSTATE_SIZE + 1] = { 0 };
        SQLCHAR mensaje[SQL_MAX_MESSAGE_LENGTH] = { 0 };
        SQLINTEGER codigoError = 0;
        SQLSMALLINT longitud = 0;

        SQLRETURN diagnostico = SQLGetDiagRec(
            SQL_HANDLE_STMT,
            sentencia,
            1,
            estado,
            &codigoError,
            mensaje,
            sizeof(mensaje),
            &longitud
        );

        if (SQL_SUCCEEDED(diagnostico)) {
            cerr << "SQLSTATE: " << estado << endl;
            cerr << "Mensaje: " << mensaje << endl;

            ultimoError = string("[")
                        + reinterpret_cast<char*>(estado) + "] "
                        + reinterpret_cast<char*>(mensaje);
        }

        SQLFreeHandle(SQL_HANDLE_STMT, sentencia);

        return beneficiarios;
    }

    // Recuperar los registros obtenidos.
    while (true) {

        resultado = SQLFetch(sentencia);

        if (resultado == SQL_NO_DATA) {
            break;
        }

        if (!SQL_SUCCEEDED(resultado)) {
            ultimoError = "Error al recuperar los registros.";
            cerr << ultimoError << endl;
            break;
        }

        BeneficiarioDTO beneficiario;

        SQLCHAR dato[256] = { 0 };
        SQLLEN indicador = 0;

        // Columna 1: Id_Beneficiario
        SQLGetData(sentencia, 1, SQL_C_CHAR,
                   dato, sizeof(dato), &indicador);

        beneficiario.idBeneficiario =
            (indicador == SQL_NULL_DATA) ? "" :
            reinterpret_cast<char*>(dato);

        // Columna 2: Estado
        SQLGetData(sentencia, 2, SQL_C_CHAR,
                   dato, sizeof(dato), &indicador);

        beneficiario.estado =
            (indicador == SQL_NULL_DATA) ? "" :
            reinterpret_cast<char*>(dato);

        // Columna 3: Fecha de creacion
        SQLGetData(sentencia, 3, SQL_C_CHAR,
                   dato, sizeof(dato), &indicador);

        beneficiario.fechaCreacion =
            (indicador == SQL_NULL_DATA) ? "" :
            reinterpret_cast<char*>(dato);

        // Columna 4: Correo
        SQLGetData(sentencia, 4, SQL_C_CHAR,
                   dato, sizeof(dato), &indicador);

        beneficiario.correo =
            (indicador == SQL_NULL_DATA) ? "" :
            reinterpret_cast<char*>(dato);

        // Columna 5: Telefono
        SQLGetData(sentencia, 5, SQL_C_CHAR,
                   dato, sizeof(dato), &indicador);

        beneficiario.telefono =
            (indicador == SQL_NULL_DATA) ? "" :
            reinterpret_cast<char*>(dato);

        // Columna 6: Nombre
        SQLGetData(sentencia, 6, SQL_C_CHAR,
                   dato, sizeof(dato), &indicador);

        beneficiario.nombre =
            (indicador == SQL_NULL_DATA) ? "" :
            reinterpret_cast<char*>(dato);

        // Columna 7: Apellido
        SQLGetData(sentencia, 7, SQL_C_CHAR,
                   dato, sizeof(dato), &indicador);

        beneficiario.apellido =
            (indicador == SQL_NULL_DATA) ? "" :
            reinterpret_cast<char*>(dato);

        // Columna 8: Periodo de autorizacion
        SQLGetData(sentencia, 8, SQL_C_CHAR,
                   dato, sizeof(dato), &indicador);

        beneficiario.periodoAutorizacion =
            (indicador == SQL_NULL_DATA) ? "" :
            reinterpret_cast<char*>(dato);

        // Columna 9: Cajon asignado
        SQLGetData(sentencia, 9, SQL_C_CHAR,
                   dato, sizeof(dato), &indicador);

        beneficiario.cajonAsignado =
            (indicador == SQL_NULL_DATA) ? "" :
            reinterpret_cast<char*>(dato);

        // Columna 10: Area de estacionamiento
        SQLGetData(sentencia, 10, SQL_C_CHAR,
                   dato, sizeof(dato), &indicador);

        beneficiario.areaEstacionamiento =
            (indicador == SQL_NULL_DATA) ? "" :
            reinterpret_cast<char*>(dato);

        // Columna 11: Tipo de beneficiario
        SQLGetData(sentencia, 11, SQL_C_CHAR,
                   dato, sizeof(dato), &indicador);

        beneficiario.tipoBeneficiario =
            (indicador == SQL_NULL_DATA) ? "" :
            reinterpret_cast<char*>(dato);

        // Columna 12: Boleta o numero de empleado
        SQLGetData(sentencia, 12, SQL_C_CHAR,
                   dato, sizeof(dato), &indicador);

        beneficiario.identificadorInstitucional =
            (indicador == SQL_NULL_DATA) ? "" :
            reinterpret_cast<char*>(dato);

                // Columna 13: Inicio del periodo
        SQLGetData(sentencia, 13, SQL_C_CHAR,
                   dato, sizeof(dato), &indicador);

        beneficiario.periodoInicio =
            (indicador == SQL_NULL_DATA) ? "" :
            reinterpret_cast<char*>(dato);

        // Columna 14: Fin del periodo
        SQLGetData(sentencia, 14, SQL_C_CHAR,
                   dato, sizeof(dato), &indicador);

        beneficiario.periodoFin =
            (indicador == SQL_NULL_DATA) ? "" :
            reinterpret_cast<char*>(dato);

        // Agregar el beneficiario al vector.
        beneficiarios.push_back(beneficiario);
    }

    // Liberar los recursos de la sentencia.
    SQLFreeHandle(SQL_HANDLE_STMT, sentencia);

    return beneficiarios;
}

// Buscar un beneficiario por boleta o numero de empleado
bool BeneficiarioRepository::buscarPorIdentificador(const string& identificador, BeneficiarioDTO& resultado) {

    ultimoError.clear();

    if (!conexion.estaConectado()) {
        ultimoError = "No existe una conexion activa con la base de datos.";
        return false;
    }

    Sentencia consulta(conexion);

    // Mismas 12 columnas que obtenerTodos, con ISNULL para evitar valores NULL.
    // Los dos ? reciben el mismo valor: uno para boleta y otro para empleado.
        const string sql =
        "SELECT "
        "CONVERT(VARCHAR(10), b.Id_Beneficiario), "
        "ISNULL(cp.estado, ''), "
        "ISNULL(CONVERT(VARCHAR(10), cp.fecha_creacion, 120), ''), "
        "ISNULL(cp.correo, ''), "
        "ISNULL(cp.telefono, ''), "
        "cp.nombre, "
        "cp.apellido, "
        "ISNULL(b.Periodo, ''), "
        "ISNULL(CONVERT(VARCHAR(20), c.Num_cajon), ''), "
        "ISNULL(z.Nombre_Zona, ''), "
        "ISNULL(b.Tipo_Beneficiario, ''), "
        "COALESCE(e.Num_Boleta, d.Num_Empleado, ''), "
        "ISNULL(CONVERT(VARCHAR(10), b.Periodo_Inicio, 120), ''), "
        "ISNULL(CONVERT(VARCHAR(10), b.Periodo_Fin, 120), '') "
        "FROM Beneficiario b "
        "INNER JOIN CuentaPerfil cp ON b.Id_Beneficiario = cp.id_cuenta "
        "LEFT JOIN Cajones c ON b.Cajon_Id = c.Id_Cajon "
        "LEFT JOIN Zonas z ON c.Zona_Id = z.Id_Zona "
        "LEFT JOIN Estudiante e ON b.Id_Beneficiario = e.Id_Beneficiario "
        "LEFT JOIN DocenteProfesor d ON b.Id_Beneficiario = d.Id_Beneficiario "
        "WHERE e.Num_Boleta = ? OR d.Num_Empleado = ?";

    if (!consulta.preparar(sql)) {
        ultimoError = consulta.getUltimoError();
        return false;
    }

    consulta.bindTexto(1, identificador);
    consulta.bindTexto(2, identificador);

    if (!consulta.ejecutar()) {
        ultimoError = consulta.getUltimoError();
        return false;
    }

    if (!consulta.siguiente()) {
        ultimoError = "No se encontro un beneficiario con ese identificador.";
        return false;
    }

    resultado.idBeneficiario            = consulta.leerTexto(1);
    resultado.estado                    = consulta.leerTexto(2);
    resultado.fechaCreacion             = consulta.leerTexto(3);
    resultado.correo                    = consulta.leerTexto(4);
    resultado.telefono                  = consulta.leerTexto(5);
    resultado.nombre                    = consulta.leerTexto(6);
    resultado.apellido                  = consulta.leerTexto(7);
    resultado.periodoAutorizacion       = consulta.leerTexto(8);
    resultado.cajonAsignado             = consulta.leerTexto(9);
    resultado.areaEstacionamiento       = consulta.leerTexto(10);
    resultado.tipoBeneficiario          = consulta.leerTexto(11);
    resultado.identificadorInstitucional = consulta.leerTexto(12);
    resultado.periodoInicio             = consulta.leerTexto(13);
    resultado.periodoFin                = consulta.leerTexto(14);

    return true;
}

// Insertar un beneficiario con su registro de Estudiante o DocenteProfesor
bool BeneficiarioRepository::insertar(const BeneficiarioDTO& beneficiario, int& idGenerado) {
    return insertar(beneficiario, beneficiario.identificadorInstitucional, "", idGenerado);
}

bool BeneficiarioRepository::insertar(const BeneficiarioDTO& beneficiario, const string& usuario,
                                      const string& contrasenaHash, int& idGenerado) {

    ultimoError.clear();

    if (!conexion.estaConectado()) {
        ultimoError = "No existe una conexion activa con la base de datos.";
        return false;
    }

    Sentencia consulta(conexion);

    const string estado = beneficiario.estado.empty() ? "Activo" : beneficiario.estado;

    // Todo en una transaccion: si algo falla (XACT_ABORT), se revierte completo.
    // SET NOCOUNT ON evita resultados de "filas afectadas" antes del SELECT final.
    // Sin fechas/cajon explicitos, asigna el periodo correspondiente y el primer cajon libre.
        const string sql =
        "SET NOCOUNT ON; "
        "SET XACT_ABORT ON; "
        "BEGIN TRAN; "
        "DECLARE @numeroCajonTexto VARCHAR(20) = NULLIF(?, ''); "
        "DECLARE @numCajon INT = TRY_CONVERT(INT, @numeroCajonTexto); "
        "DECLARE @cajon INT = NULL; "
        "IF @numeroCajonTexto IS NOT NULL AND @numCajon IS NULL "
        "THROW 50001, 'El numero de cajon no es valido.', 1; "
        "IF @numCajon IS NULL "
        "BEGIN "
        "SELECT TOP (1) @cajon = c.Id_Cajon FROM Cajones c WITH (UPDLOCK, HOLDLOCK) "
        "WHERE c.Estado = 'Libre' "
        "AND NOT EXISTS (SELECT 1 FROM Beneficiario b WITH (UPDLOCK, HOLDLOCK) "
        "WHERE b.Cajon_Id = c.Id_Cajon) "
        "ORDER BY c.Id_Cajon; "
        "IF @cajon IS NULL THROW 50002, 'No hay cajones libres sin asignar.', 1; "
        "END "
        "ELSE "
        "BEGIN "
        "SELECT @cajon = c.Id_Cajon FROM Cajones c INNER JOIN Zonas z ON c.Zona_Id = z.Id_Zona "
        "WHERE c.Num_cajon = @numCajon AND z.Nombre_Zona = ?; "
        "IF @cajon IS NULL THROW 50003, 'El cajon indicado no existe.', 1; "
        "END "
        "DECLARE @periodoAlta VARCHAR(15) = NULLIF(?, ''); "
        "DECLARE @inicioAlta DATE = TRY_CONVERT(DATE, NULLIF(?, ''), 23); "
        "DECLARE @finAlta DATE = TRY_CONVERT(DATE, NULLIF(?, ''), 23); "
        "IF @periodoAlta IS NULL AND @inicioAlta IS NULL AND @finAlta IS NULL "
        "BEGIN "
        "DECLARE @hoy DATE = CAST(GETDATE() AS DATE); "
        "DECLARE @anio INT = YEAR(@hoy); "
        "DECLARE @mes INT = MONTH(@hoy); "
        "IF @mes >= 8 "
        "BEGIN "
        "SET @periodoAlta = CONCAT(@anio, '-2'); "
        "SET @inicioAlta = DATEFROMPARTS(@anio, 8, 10); "
        "SET @finAlta = DATEFROMPARTS(@anio + 1, 1, 31); "
        "END "
        "ELSE IF @mes >= 2 "
        "BEGIN "
        "SET @periodoAlta = CONCAT(@anio, '-1'); "
        "SET @inicioAlta = DATEFROMPARTS(@anio, 2, 1); "
        "SET @finAlta = DATEFROMPARTS(@anio, 7, 31); "
        "END "
        "ELSE "
        "BEGIN "
        "SET @periodoAlta = CONCAT(@anio - 1, '-2'); "
        "SET @inicioAlta = DATEFROMPARTS(@anio - 1, 8, 10); "
        "SET @finAlta = DATEFROMPARTS(@anio, 1, 31); "
        "END "
        "END "
        "INSERT INTO CuentaPerfil (estado, fecha_creacion, correo, Usuario, Contrasena_Hash, "
        "telefono, nombre, apellido, tipo_cuenta) "
        "VALUES (?, CAST(SYSDATETIME() AS DATE), ?, ?, ?, ?, ?, ?, 'Beneficiario'); " // 6 a 12
        "DECLARE @id INT = SCOPE_IDENTITY(); "
        "INSERT INTO Beneficiario (Id_Beneficiario, Periodo, Periodo_Inicio, "
        "Periodo_Fin, Tipo_Beneficiario, Cajon_Id) "
        "VALUES (@id, @periodoAlta, @inicioAlta, @finAlta, ?, @cajon); "          // 13
        "IF ? = 'Estudiante' "                                                    // 14
        "INSERT INTO Estudiante (Id_Beneficiario, Num_Boleta) VALUES (@id, ?); "  // 15
        "ELSE "
        "INSERT INTO DocenteProfesor (Id_Beneficiario, Num_Empleado) VALUES (@id, ?); " // 16
        "COMMIT; "
        "SELECT @id;";

    if (!consulta.preparar(sql)) {
        ultimoError = consulta.getUltimoError();
        return false;
    }

    consulta.bindTexto(1, beneficiario.cajonAsignado);
    consulta.bindTexto(2, beneficiario.areaEstacionamiento);
    consulta.bindTexto(3, beneficiario.periodoAutorizacion);
    consulta.bindTexto(4, beneficiario.periodoInicio);
    consulta.bindTexto(5, beneficiario.periodoFin);
    consulta.bindTexto(6, estado);
    consulta.bindTexto(7, beneficiario.correo);
    consulta.bindTexto(8, usuario);
    consulta.bindTexto(9, contrasenaHash);
    consulta.bindTexto(10, beneficiario.telefono);
    consulta.bindTexto(11, beneficiario.nombre);
    consulta.bindTexto(12, beneficiario.apellido);
    consulta.bindTexto(13, beneficiario.tipoBeneficiario);
    consulta.bindTexto(14, beneficiario.tipoBeneficiario);
    consulta.bindTexto(15, beneficiario.identificadorInstitucional);
    consulta.bindTexto(16, beneficiario.identificadorInstitucional);

    if (!consulta.ejecutar()) {
        ultimoError = consulta.getUltimoError();
        return false;
    }

    if (!consulta.siguiente()) {
        ultimoError = "No se pudo obtener el id generado.";
        return false;
    }

    idGenerado = consulta.leerEntero(1);
    return true;
}

// Actualizar datos basicos de un beneficiario
bool BeneficiarioRepository::actualizar(const BeneficiarioDTO& beneficiario) {

    ultimoError.clear();

    if (!conexion.estaConectado()) {
        ultimoError = "No existe una conexion activa con la base de datos.";
        return false;
    }

    int id = 0;
    try {
        id = stoi(beneficiario.idBeneficiario);
    } catch (...) {
        ultimoError = "El id del beneficiario no es valido.";
        return false;
    }

    Sentencia consulta(conexion);

    const string estado = beneficiario.estado.empty() ? "Activo" : beneficiario.estado;

    const string sql =
        "SET NOCOUNT ON; "
        "SET XACT_ABORT ON; "
        "BEGIN TRAN; "
        "UPDATE CuentaPerfil SET nombre = ?, apellido = ?, correo = ?, "
        "telefono = ?, estado = ? "
        "WHERE id_cuenta = ?; "                                                  // 1 a 6
        "DECLARE @filas INT = @@ROWCOUNT; "
        "UPDATE Beneficiario SET Periodo = ? WHERE Id_Beneficiario = ?; "        // 7, 8
        "COMMIT; "
        "SELECT @filas;";

    if (!consulta.preparar(sql)) {
        ultimoError = consulta.getUltimoError();
        return false;
    }

    consulta.bindTexto(1, beneficiario.nombre);
    consulta.bindTexto(2, beneficiario.apellido);
    consulta.bindTexto(3, beneficiario.correo);
    consulta.bindTexto(4, beneficiario.telefono);
    consulta.bindTexto(5, estado);
    consulta.bindEntero(6, id);
    consulta.bindTexto(7, beneficiario.periodoAutorizacion);
    consulta.bindEntero(8, id);

    
    if (!consulta.ejecutar()) {
        ultimoError = consulta.getUltimoError();
        return false;
    }

    if (!consulta.siguiente() || consulta.leerEntero(1) == 0) {
        ultimoError = "No existe un beneficiario con ese id.";
        return false;
    }

    return true;
}

// Verificar si el periodo de autorizacion esta vigente hoy
bool BeneficiarioRepository::periodoVigente(int idBeneficiario, bool& vigente) {

    ultimoError.clear();
    vigente = false;

    if (!conexion.estaConectado()) {
        ultimoError = "No existe una conexion activa con la base de datos.";
        return false;
    }

    Sentencia consulta(conexion);

    const string sql =
        "SELECT CASE WHEN CAST(SYSDATETIME() AS DATE) "
        "BETWEEN Periodo_Inicio AND Periodo_Fin THEN 1 ELSE 0 END "
        "FROM Beneficiario WHERE Id_Beneficiario = ?";

    if (!consulta.preparar(sql)) {
        ultimoError = consulta.getUltimoError();
        return false;
    }

    consulta.bindEntero(1, idBeneficiario);

    if (!consulta.ejecutar()) {
        ultimoError = consulta.getUltimoError();
        return false;
    }

    if (!consulta.siguiente()) {
        ultimoError = "No existe un beneficiario con ese id.";
        return false;
    }

    vigente = (consulta.leerEntero(1) == 1);
    return true;
}

// Cambiar el estado de la cuenta de un beneficiario
bool BeneficiarioRepository::cambiarEstado(int idBeneficiario, const string& nuevoEstado) {

    ultimoError.clear();

    if (!conexion.estaConectado()) {
        ultimoError = "No existe una conexion activa con la base de datos.";
        return false;
    }

    Sentencia consulta(conexion);

    const string sql =
        "SET NOCOUNT ON; "
        "UPDATE CuentaPerfil SET estado = ? WHERE id_cuenta = ?; "
        "SELECT @@ROWCOUNT;";

    if (!consulta.preparar(sql)) {
        ultimoError = consulta.getUltimoError();
        return false;
    }

    consulta.bindTexto(1, nuevoEstado);
    consulta.bindEntero(2, idBeneficiario);

    if (!consulta.ejecutar()) {
        ultimoError = consulta.getUltimoError();
        return false;
    }

    if (!consulta.siguiente() || consulta.leerEntero(1) == 0) {
        ultimoError = "No existe un beneficiario con ese id.";
        return false;
    }

    return true;
}

// Renovar el periodo de autorizacion
bool BeneficiarioRepository::renovarPeriodo(int idBeneficiario, const string& periodo, const string& inicio, const string& fin) {

    ultimoError.clear();

    if (!conexion.estaConectado()) {
        ultimoError = "No existe una conexion activa con la base de datos.";
        return false;
    }

    Sentencia consulta(conexion);

    const string sql =
        "SET NOCOUNT ON; "
        "UPDATE Beneficiario SET Periodo = ?, "
        "Periodo_Inicio = CONVERT(DATE, ?, 23), "
        "Periodo_Fin = CONVERT(DATE, ?, 23) "
        "WHERE Id_Beneficiario = ?; "
        "SELECT @@ROWCOUNT;";

    if (!consulta.preparar(sql)) {
        ultimoError = consulta.getUltimoError();
        return false;
    }

    consulta.bindTexto(1, periodo);
    consulta.bindTexto(2, inicio);
    consulta.bindTexto(3, fin);
    consulta.bindEntero(4, idBeneficiario);

    if (!consulta.ejecutar()) {
        ultimoError = consulta.getUltimoError();
        return false;
    }

    if (!consulta.siguiente() || consulta.leerEntero(1) == 0) {
        ultimoError = "No existe un beneficiario con ese id.";
        return false;
    }

    return true;
}

// Cambiar el cajon asignado a un beneficiario
bool BeneficiarioRepository::cambiarCajon(int idBeneficiario, int numCajon, const string& zona) {

    ultimoError.clear();

    if (!conexion.estaConectado()) {
        ultimoError = "No existe una conexion activa con la base de datos.";
        return false;
    }

    Sentencia consulta(conexion);

    const string sql =
        "SET NOCOUNT ON; "
        "SET XACT_ABORT ON; "
        "BEGIN TRAN; "
        "DECLARE @id INT = ?; "                                                     // 1
        "IF NOT EXISTS (SELECT 1 FROM Beneficiario WITH (UPDLOCK) "
        "WHERE Id_Beneficiario = @id) "
        "THROW 50040, 'El beneficiario no existe.', 1; "
        "DECLARE @cajon INT = (SELECT c.Id_Cajon FROM Cajones c "
        "INNER JOIN Zonas z ON c.Zona_Id = z.Id_Zona "
        "WHERE c.Num_cajon = ? AND z.Nombre_Zona = ?); "                            // 2, 3
        "IF @cajon IS NULL THROW 50041, 'El cajon indicado no existe.', 1; "
        "IF EXISTS (SELECT 1 FROM Beneficiario "
        "WHERE Id_Beneficiario = @id AND Cajon_Id = @cajon) "
        "THROW 50042, 'El beneficiario ya tiene asignado ese cajon.', 1; "
        "IF EXISTS (SELECT 1 FROM Beneficiario WHERE Cajon_Id = @cajon) "
        "THROW 50043, 'El cajon indicado ya esta asignado a otro beneficiario.', 1; "
        "IF EXISTS (SELECT 1 FROM Cajones "
        "WHERE Id_Cajon = @cajon AND Estado = 'Deshabilitado') "
        "THROW 50044, 'El cajon indicado esta deshabilitado.', 1; "
        "IF EXISTS (SELECT 1 FROM Registros "
        "WHERE Beneficiario_Id = @id AND FechaHora_Salida IS NULL) "
        "THROW 50045, 'No se puede cambiar el cajon: el beneficiario tiene un vehiculo dentro.', 1; "
        "UPDATE Beneficiario SET Cajon_Id = @cajon WHERE Id_Beneficiario = @id; "
        "COMMIT; "
        "SELECT 1;";

    if (!consulta.preparar(sql)) {
        ultimoError = consulta.getUltimoError();
        return false;
    }

    consulta.bindEntero(1, idBeneficiario);
    consulta.bindEntero(2, numCajon);
    consulta.bindTexto(3, zona);

    if (!consulta.ejecutar()) {
        ultimoError = consulta.getUltimoError();
        return false;
    }

    return true;
}

// Obtener el ultimo error del repositorio.
string BeneficiarioRepository::getUltimoError() const {
    return ultimoError;
}