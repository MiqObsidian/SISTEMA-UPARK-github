#include "IncidenciaRepository.h"
#include "../Database/Sentencia.h"

using namespace std;

// Comprueba que el estado sea uno de los dos permitidos
static bool estadoValido(const string& estado) {
    return estado == "Abierta" || estado == "Resuelta";
}

// Convierte el estado de texto al bit de la BD
static int estadoABit(const string& estado) {
    return estado == "Abierta" ? 1 : 0;
}

// Columnas comunes de las consultas de incidencias (9 columnas)
static const string SELECT_INCIDENCIA =
    "SELECT "
    "CONVERT(VARCHAR(10), i.Id_Incidencias), "
    "ISNULL(i.Tipo_Incidencia, ''), "
    "ISNULL(i.Descripcion, ''), "
    "CASE WHEN i.Estado = 1 THEN 'Abierta' ELSE 'Resuelta' END, "
    "ISNULL(CONVERT(VARCHAR(10), i.Fecha_Creacion, 120), ''), "
    "ISNULL(CONVERT(VARCHAR(10), i.Registro_Id), ''), "
    "ISNULL(CONVERT(VARCHAR(10), i.Operador_Id), ''), "
    "ISNULL(LTRIM(RTRIM(cp.nombre + ' ' + cp.apellido)), ''), "
    "ISNULL(v.Placas, '') "
    "FROM Incidencias i "
    "LEFT JOIN Registros r ON i.Registro_Id = r.Id_Registro "
    "LEFT JOIN Beneficiario b ON r.Beneficiario_Id = b.Id_Beneficiario "
    "LEFT JOIN CuentaPerfil cp ON b.Id_Beneficiario = cp.id_cuenta "
    "LEFT JOIN Vehiculo v ON r.Vehiculo_Id = v.Id_Vehiculo ";

// Llena un IncidenciaDTO con la fila actual de la sentencia
static IncidenciaDTO leerIncidencia(Sentencia& consulta) {
    IncidenciaDTO i;
    i.idIncidencia   = consulta.leerTexto(1);
    i.tipoIncidencia = consulta.leerTexto(2);
    i.descripcion    = consulta.leerTexto(3);
    i.estado         = consulta.leerTexto(4);
    i.fechaCreacion  = consulta.leerTexto(5);
    i.idRegistro     = consulta.leerTexto(6);
    i.idOperador     = consulta.leerTexto(7);
    i.nombreBeneficiario = consulta.leerTexto(8);
    i.placaVehiculo = consulta.leerTexto(9);
    return i;
}

// Constructor
IncidenciaRepository::IncidenciaRepository(ConexionBD& conexion)
    : conexion(conexion) {
}

// Registrar una incidencia
bool IncidenciaRepository::registrar(const IncidenciaDTO& incidencia, int& idGenerado) {

    ultimoError.clear();

    if (!conexion.estaConectado()) {
        ultimoError = "No existe una conexion activa con la base de datos.";
        return false;
    }

    if (incidencia.tipoIncidencia.empty() || incidencia.tipoIncidencia.size() > 200) {
        ultimoError = "El tipo de incidencia es obligatorio (maximo 200 caracteres).";
        return false;
    }

    if (incidencia.descripcion.size() > 200) {
        ultimoError = "La descripcion no puede superar 200 caracteres.";
        return false;
    }

    int idRegistro = 0;
    int idOperador = 0;
    try {
        idRegistro = stoi(incidencia.idRegistro);
        idOperador = stoi(incidencia.idOperador);
    } catch (...) {
        ultimoError = "El id de registro o de operador no es valido.";
        return false;
    }

    Sentencia consulta(conexion);

    const string sql =
        "SET NOCOUNT ON; "
        "SET XACT_ABORT ON; "
        "BEGIN TRAN; "
        "IF NOT EXISTS (SELECT 1 FROM Registros WHERE Id_Registro = ?) "           // 1
        "THROW 50020, 'El registro indicado no existe.', 1; "
        "IF NOT EXISTS (SELECT 1 FROM Operador WHERE Id_Operador = ?) "            // 2
        "THROW 50021, 'El operador indicado no existe.', 1; "
        "INSERT INTO Incidencias (Tipo_Incidencia, Descripcion, Estado, "
        "Fecha_Creacion, Registro_Id, Operador_Id) "
        "VALUES (?, ?, 1, CAST(SYSDATETIME() AS DATE), ?, ?); "                    // 3 a 6
        "DECLARE @id INT = SCOPE_IDENTITY(); "
        "COMMIT; "
        "SELECT @id;";

    if (!consulta.preparar(sql)) {
        ultimoError = consulta.getUltimoError();
        return false;
    }

    consulta.bindEntero(1, idRegistro);
    consulta.bindEntero(2, idOperador);
    consulta.bindTexto(3, incidencia.tipoIncidencia);
    consulta.bindTexto(4, incidencia.descripcion);
    consulta.bindEntero(5, idRegistro);
    consulta.bindEntero(6, idOperador);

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

// Buscar una incidencia por id
bool IncidenciaRepository::buscarPorId(int idIncidencia, IncidenciaDTO& resultado) {

    ultimoError.clear();

    if (!conexion.estaConectado()) {
        ultimoError = "No existe una conexion activa con la base de datos.";
        return false;
    }

    Sentencia consulta(conexion);

    if (!consulta.preparar(SELECT_INCIDENCIA + "WHERE i.Id_Incidencias = ?")) {
        ultimoError = consulta.getUltimoError();
        return false;
    }

    consulta.bindEntero(1, idIncidencia);

    if (!consulta.ejecutar()) {
        ultimoError = consulta.getUltimoError();
        return false;
    }

    if (!consulta.siguiente()) {
        ultimoError = "No existe una incidencia con ese id.";
        return false;
    }

    resultado = leerIncidencia(consulta);
    return true;
}

// Listar incidencias por estado
vector<IncidenciaDTO> IncidenciaRepository::listarPorEstado(const string& estado) {

    vector<IncidenciaDTO> incidencias;
    ultimoError.clear();

    if (!estadoValido(estado)) {
        ultimoError = "Estado no valido. Use Abierta o Resuelta.";
        return incidencias;
    }

    if (!conexion.estaConectado()) {
        ultimoError = "No existe una conexion activa con la base de datos.";
        return incidencias;
    }

    Sentencia consulta(conexion);

    if (!consulta.preparar(SELECT_INCIDENCIA + "WHERE i.Estado = ? ORDER BY i.Id_Incidencias")) {
        ultimoError = consulta.getUltimoError();
        return incidencias;
    }

    consulta.bindEntero(1, estadoABit(estado));

    if (!consulta.ejecutar()) {
        ultimoError = consulta.getUltimoError();
        return incidencias;
    }

    while (consulta.siguiente()) {
        incidencias.push_back(leerIncidencia(consulta));
    }

    return incidencias;
}

// Cambiar el estado de una incidencia
bool IncidenciaRepository::cambiarEstado(int idIncidencia, const string& nuevoEstado) {

    ultimoError.clear();

    if (!estadoValido(nuevoEstado)) {
        ultimoError = "Estado no valido. Use Abierta o Resuelta.";
        return false;
    }

    if (!conexion.estaConectado()) {
        ultimoError = "No existe una conexion activa con la base de datos.";
        return false;
    }

    Sentencia consulta(conexion);

    const string sql =
        "SET NOCOUNT ON; "
        "UPDATE Incidencias SET Estado = ? WHERE Id_Incidencias = ?; "
        "SELECT @@ROWCOUNT;";

    if (!consulta.preparar(sql)) {
        ultimoError = consulta.getUltimoError();
        return false;
    }

    consulta.bindEntero(1, estadoABit(nuevoEstado));
    consulta.bindEntero(2, idIncidencia);

    if (!consulta.ejecutar()) {
        ultimoError = consulta.getUltimoError();
        return false;
    }

    if (!consulta.siguiente() || consulta.leerEntero(1) == 0) {
        ultimoError = "No existe una incidencia con ese id.";
        return false;
    }

    return true;
}

// Obtener el ultimo error del repositorio.
string IncidenciaRepository::getUltimoError() const {
    return ultimoError;
}