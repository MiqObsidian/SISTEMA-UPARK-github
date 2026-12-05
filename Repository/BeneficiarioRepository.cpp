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
        "CONVERT(VARCHAR(5), b.Estado), "
        "CAST('' AS VARCHAR(10)), "
        "b.Correo, "
        "b.Telefono, "
        "b.Nombre, "
        "b.Apellido, "
        "b.Periodo, "
        "CONVERT(VARCHAR(20), c.Num_cajon), "
        "z.Nombre_Zona, "
        "b.Tipo_Beneficiario, "
        "COALESCE(e.Num_Boleta, d.Num_Empleado, '') "
        "FROM Beneficiario b "
        "INNER JOIN Cajones c "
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
        "CONVERT(VARCHAR(5), b.Estado), "
        "CAST('' AS VARCHAR(10)), "
        "ISNULL(b.Correo, ''), "
        "ISNULL(b.Telefono, ''), "
        "b.Nombre, "
        "b.Apellido, "
        "ISNULL(b.Periodo, ''), "
        "CONVERT(VARCHAR(20), c.Num_cajon), "
        "ISNULL(z.Nombre_Zona, ''), "
        "ISNULL(b.Tipo_Beneficiario, ''), "
        "COALESCE(e.Num_Boleta, d.Num_Empleado, '') "
        "FROM Beneficiario b "
        "INNER JOIN Cajones c ON b.Cajon_Id = c.Id_Cajon "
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

    return true;
}

// Insertar un beneficiario con su registro de Estudiante o DocenteProfesor
bool BeneficiarioRepository::insertar(const BeneficiarioDTO& beneficiario, int& idGenerado) {

    ultimoError.clear();

    if (!conexion.estaConectado()) {
        ultimoError = "No existe una conexion activa con la base de datos.";
        return false;
    }

    int numCajon = 0;
    try {
        numCajon = stoi(beneficiario.cajonAsignado);
    } catch (...) {
        ultimoError = "El numero de cajon no es valido.";
        return false;
    }

    Sentencia consulta(conexion);

    // Todo en una transaccion: si algo falla (XACT_ABORT), se revierte completo.
    // SET NOCOUNT ON evita resultados de "filas afectadas" antes del SELECT final.
    const string sql =
        "SET NOCOUNT ON; "
        "SET XACT_ABORT ON; "
        "BEGIN TRAN; "
        "DECLARE @cajon INT = (SELECT c.Id_Cajon FROM Cajones c "
        "INNER JOIN Zonas z ON c.Zona_Id = z.Id_Zona "
        "WHERE c.Num_cajon = ? AND z.Nombre_Zona = ?); "                         // 1, 2
        "IF @cajon IS NULL THROW 50001, 'El cajon indicado no existe.', 1; "
        "INSERT INTO Beneficiario (Nombre, Apellido, Periodo, Tipo_Beneficiario, "
        "Correo, Estado, Telefono, Cajon_Id) "
        "VALUES (?, ?, ?, ?, ?, ?, ?, @cajon); "                                 // 3 a 9
        "DECLARE @id INT = SCOPE_IDENTITY(); "
        "IF ? = 'Estudiante' "                                                    // 10
        "INSERT INTO Estudiante (Id_Beneficiario, Num_Boleta) VALUES (@id, ?); "  // 11
        "ELSE "
        "INSERT INTO DocenteProfesor (Id_Beneficiario, Num_Empleado) VALUES (@id, ?); " // 12
        "COMMIT; "
        "SELECT @id;";

    if (!consulta.preparar(sql)) {
        ultimoError = consulta.getUltimoError();
        return false;
    }

    consulta.bindEntero(1, numCajon);
    consulta.bindTexto(2, beneficiario.areaEstacionamiento);
    consulta.bindTexto(3, beneficiario.nombre);
    consulta.bindTexto(4, beneficiario.apellido);
    consulta.bindTexto(5, beneficiario.periodoAutorizacion);
    consulta.bindTexto(6, beneficiario.tipoBeneficiario);
    consulta.bindTexto(7, beneficiario.correo);
    consulta.bindEntero(8, beneficiario.estado == "0" ? 0 : 1);
    consulta.bindTexto(9, beneficiario.telefono);
    consulta.bindTexto(10, beneficiario.tipoBeneficiario);
    consulta.bindTexto(11, beneficiario.identificadorInstitucional);
    consulta.bindTexto(12, beneficiario.identificadorInstitucional);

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

    const string sql =
        "SET NOCOUNT ON; "
        "UPDATE Beneficiario SET Nombre = ?, Apellido = ?, Periodo = ?, "
        "Correo = ?, Estado = ?, Telefono = ? "
        "WHERE Id_Beneficiario = ?; "
        "SELECT @@ROWCOUNT;";

    if (!consulta.preparar(sql)) {
        ultimoError = consulta.getUltimoError();
        return false;
    }

    consulta.bindTexto(1, beneficiario.nombre);
    consulta.bindTexto(2, beneficiario.apellido);
    consulta.bindTexto(3, beneficiario.periodoAutorizacion);
    consulta.bindTexto(4, beneficiario.correo);
    consulta.bindEntero(5, beneficiario.estado == "0" ? 0 : 1);
    consulta.bindTexto(6, beneficiario.telefono);
    consulta.bindEntero(7, id);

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


// Obtener el ultimo error del repositorio.
string BeneficiarioRepository::getUltimoError() const {
    return ultimoError;
}