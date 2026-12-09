#include "CajonRepository.h"
#include "../Database/Sentencia.h"

using namespace std;

// Comprueba que el estado sea uno de los tres permitidos
static bool estadoValido(const string& estado) {
    return estado == "Libre" || estado == "Ocupado" || estado == "Deshabilitado";
}

// Columnas comunes de las consultas de cajon
static const string SELECT_CAJON =
    "SELECT "
    "CONVERT(VARCHAR(10), c.Id_Cajon), "
    "CONVERT(VARCHAR(10), c.Num_cajon), "
    "ISNULL(c.Estado, ''), "
    "ISNULL(z.Nombre_Zona, ''), "
    "ISNULL(c.Seccion, 'A'), "
    "c.Fila, "
    "ISNULL(vehiculoActual.Tipo, ''), "
    "ISNULL(vehiculoActual.Fabricante, ''), "
    "ISNULL(vehiculoActual.Modelo, ''), "
    "ISNULL(vehiculoActual.Placas, ''), "
    "ISNULL(LTRIM(RTRIM(CONCAT(cuentaAsignada.nombre, ' ', cuentaAsignada.apellido))), ''), "
    "ISNULL(COALESCE(estudianteAsignado.Num_Boleta, docenteAsignado.Num_Empleado, ''), ''), "
    "ISNULL(vehiculosRegistrados.Detalle, '') "
    "FROM Cajones c "
    "LEFT JOIN Zonas z ON c.Zona_Id = z.Id_Zona "
    "LEFT JOIN Beneficiario beneficiarioAsignado ON beneficiarioAsignado.Cajon_Id = c.Id_Cajon "
    "LEFT JOIN CuentaPerfil cuentaAsignada ON cuentaAsignada.id_cuenta = beneficiarioAsignado.Id_Beneficiario "
    "LEFT JOIN Estudiante estudianteAsignado ON estudianteAsignado.Id_Beneficiario = beneficiarioAsignado.Id_Beneficiario "
    "LEFT JOIN DocenteProfesor docenteAsignado ON docenteAsignado.Id_Beneficiario = beneficiarioAsignado.Id_Beneficiario "
    "OUTER APPLY ("
    "SELECT TOP 1 v.Tipo, v.Fabricante, v.Modelo, v.Placas "
    "FROM Beneficiario b "
    "INNER JOIN Registros r ON r.Beneficiario_Id = b.Id_Beneficiario "
    "INNER JOIN Vehiculo v ON v.Id_Vehiculo = r.Vehiculo_Id "
    "WHERE b.Cajon_Id = c.Id_Cajon AND r.FechaHora_Salida IS NULL "
    "ORDER BY r.FechaHora_Entrada DESC, r.Id_Registro DESC"
    ") vehiculoActual "
    "OUTER APPLY ("
    "SELECT STUFF(("
    "SELECT CHAR(10) + CONCAT(v.Placas, ' - ', v.Fabricante, ' ', v.Modelo) "
    "FROM Vehiculo v "
    "WHERE v.Beneficiario_Id = beneficiarioAsignado.Id_Beneficiario "
    "ORDER BY v.Id_Vehiculo FOR XML PATH(''), TYPE"
    ").value('.', 'nvarchar(max)'), 1, 1, '') AS Detalle"
    ") vehiculosRegistrados ";

// Llena un CajonDTO con la fila actual de la sentencia
static CajonDTO leerCajon(Sentencia& consulta) {
    CajonDTO c;
    c.idCajon  = consulta.leerTexto(1);
    c.numCajon = consulta.leerTexto(2);
    c.estado   = consulta.leerTexto(3);
    c.zona     = consulta.leerTexto(4);
    c.seccion  = consulta.leerTexto(5);
    c.fila     = consulta.leerEntero(6);
    c.tipoVehiculo = consulta.leerTexto(7);
    c.fabricanteVehiculo = consulta.leerTexto(8);
    c.modeloVehiculo = consulta.leerTexto(9);
    c.placaVehiculo = consulta.leerTexto(10);
    c.nombreBeneficiario = consulta.leerTexto(11);
    c.identificadorBeneficiario = consulta.leerTexto(12);
    c.vehiculosRegistrados = consulta.leerTexto(13);
    return c;
}

// Constructor
CajonRepository::CajonRepository(ConexionBD& conexion)
    : conexion(conexion) {
}

// Buscar un cajon por id
bool CajonRepository::buscarPorId(int idCajon, CajonDTO& resultado) {

    ultimoError.clear();

    if (!conexion.estaConectado()) {
        ultimoError = "No existe una conexion activa con la base de datos.";
        return false;
    }

    Sentencia consulta(conexion);

    if (!consulta.preparar(SELECT_CAJON + "WHERE c.Id_Cajon = ?")) {
        ultimoError = consulta.getUltimoError();
        return false;
    }

    consulta.bindEntero(1, idCajon);

    if (!consulta.ejecutar()) {
        ultimoError = consulta.getUltimoError();
        return false;
    }

    if (!consulta.siguiente()) {
        ultimoError = "No existe un cajon con ese id.";
        return false;
    }

    resultado = leerCajon(consulta);
    return true;
}

// Buscar un cajon por numero y zona
bool CajonRepository::buscarPorNumeroYZona(int numCajon, const string& zona, CajonDTO& resultado) {

    ultimoError.clear();

    if (!conexion.estaConectado()) {
        ultimoError = "No existe una conexion activa con la base de datos.";
        return false;
    }

    Sentencia consulta(conexion);

    if (!consulta.preparar(SELECT_CAJON + "WHERE c.Num_cajon = ? AND z.Nombre_Zona = ?")) {
        ultimoError = consulta.getUltimoError();
        return false;
    }

    consulta.bindEntero(1, numCajon);
    consulta.bindTexto(2, zona);

    if (!consulta.ejecutar()) {
        ultimoError = consulta.getUltimoError();
        return false;
    }

    if (!consulta.siguiente()) {
        ultimoError = "No existe un cajon con ese numero en esa zona.";
        return false;
    }

    resultado = leerCajon(consulta);
    return true;
}

// Cambiar el estado de un cajon
bool CajonRepository::cambiarEstado(int idCajon, const string& nuevoEstado) {

    ultimoError.clear();

    if (!estadoValido(nuevoEstado)) {
        ultimoError = "Estado no valido. Use Libre, Ocupado o Deshabilitado.";
        return false;
    }

    if (!conexion.estaConectado()) {
        ultimoError = "No existe una conexion activa con la base de datos.";
        return false;
    }

    Sentencia consulta(conexion);

    const string sql =
        "SET NOCOUNT ON; "
        "UPDATE Cajones SET Estado = ? WHERE Id_Cajon = ?; "
        "SELECT @@ROWCOUNT;";

    if (!consulta.preparar(sql)) {
        ultimoError = consulta.getUltimoError();
        return false;
    }

    consulta.bindTexto(1, nuevoEstado);
    consulta.bindEntero(2, idCajon);

    if (!consulta.ejecutar()) {
        ultimoError = consulta.getUltimoError();
        return false;
    }

    if (!consulta.siguiente() || consulta.leerEntero(1) == 0) {
        ultimoError = "No existe un cajon con ese id.";
        return false;
    }

    return true;
}

// Listar cajones por estado
vector<CajonDTO> CajonRepository::listarPorEstado(const string& estado) {

    vector<CajonDTO> cajones;
    ultimoError.clear();

    if (!estadoValido(estado)) {
        ultimoError = "Estado no valido. Use Libre, Ocupado o Deshabilitado.";
        return cajones;
    }

    if (!conexion.estaConectado()) {
        ultimoError = "No existe una conexion activa con la base de datos.";
        return cajones;
    }

    Sentencia consulta(conexion);

    if (!consulta.preparar(SELECT_CAJON + "WHERE c.Estado = ? ORDER BY c.Id_Cajon")) {
        ultimoError = consulta.getUltimoError();
        return cajones;
    }

    consulta.bindTexto(1, estado);

    if (!consulta.ejecutar()) {
        ultimoError = consulta.getUltimoError();
        return cajones;
    }

    while (consulta.siguiente()) {
        cajones.push_back(leerCajon(consulta));
    }

    return cajones;
}

vector<CajonDTO> CajonRepository::listarTodos() {
    vector<CajonDTO> cajones;
    ultimoError.clear();

    if (!conexion.estaConectado()) {
        ultimoError = "No existe una conexion activa con la base de datos.";
        return cajones;
    }

    Sentencia consulta(conexion);
    if (!consulta.preparar(SELECT_CAJON +
            "ORDER BY z.Nombre_Zona, c.Seccion, c.Fila, c.Num_cajon, c.Id_Cajon")) {
        ultimoError = consulta.getUltimoError();
        return cajones;
    }
    if (!consulta.ejecutar()) {
        ultimoError = consulta.getUltimoError();
        return cajones;
    }

    while (consulta.siguiente()) {
        cajones.push_back(leerCajon(consulta));
    }
    if (!consulta.getUltimoError().empty()) ultimoError = consulta.getUltimoError();
    return cajones;
}

vector<ZonaDTO> CajonRepository::listarZonas() {
    vector<ZonaDTO> zonas;
    ultimoError.clear();

    if (!conexion.estaConectado()) {
        ultimoError = "No existe una conexion activa con la base de datos.";
        return zonas;
    }

    Sentencia consulta(conexion);
    if (!consulta.preparar(
            "SELECT Nombre_Zona, ISNULL(Capacidad_Total, -1) "
            "FROM Zonas ORDER BY Nombre_Zona, Id_Zona")) {
        ultimoError = consulta.getUltimoError();
        return zonas;
    }
    if (!consulta.ejecutar()) {
        ultimoError = consulta.getUltimoError();
        return zonas;
    }

    while (consulta.siguiente()) {
        ZonaDTO zona;
        zona.nombre = consulta.leerTexto(1);
        zona.capacidadTotal = consulta.leerEntero(2);
        if (!zona.nombre.empty()) zonas.push_back(zona);
    }
    if (!consulta.getUltimoError().empty()) ultimoError = consulta.getUltimoError();
    return zonas;
}

bool CajonRepository::agregarCajon(const string& zona, const string& seccion, int fila,
                                   int idAdmin, int& numero) {
    ultimoError.clear();

    if (idAdmin <= 0 || zona.empty() || seccion.empty() || fila <= 0) {
        ultimoError = "Debe indicar zona, sección, fila y administrador válidos.";
        return false;
    }
    if (!conexion.estaConectado()) {
        ultimoError = "No existe una conexion activa con la base de datos.";
        return false;
    }

    Sentencia consulta(conexion);
    const string sql =
        "SET NOCOUNT ON; SET XACT_ABORT ON; "
        "BEGIN TRY "
        "BEGIN TRANSACTION; "
        "DECLARE @zonaId INT, @capacidad INT, @coincidencias INT, @actuales INT, @numero INT; "
        "SELECT @zonaId = MIN(Id_Zona), @capacidad = MIN(Capacidad_Total), "
        "@coincidencias = COUNT(*) FROM Zonas WITH (UPDLOCK, HOLDLOCK) WHERE Nombre_Zona = ?; "
        "IF @coincidencias = 0 THROW 50001, 'La zona indicada no existe.', 1; "
        "IF @coincidencias > 1 THROW 50002, 'El nombre de zona no es único.', 1; "
        "IF @capacidad IS NULL THROW 50004, 'La zona no tiene capacidad configurada.', 1; "
        "SELECT @actuales = COUNT(*) "
        "FROM Cajones WITH (UPDLOCK, HOLDLOCK) WHERE Zona_Id = @zonaId; "
        "IF @actuales >= @capacidad "
        "THROW 50003, 'La zona ya alcanzó su capacidad configurada.', 1; "
        "SELECT @numero = CASE "
        "WHEN NOT EXISTS (SELECT 1 FROM Cajones WITH (UPDLOCK, HOLDLOCK) "
        "WHERE Zona_Id = @zonaId AND Num_cajon = 1) THEN 1 "
        "ELSE COALESCE((SELECT MIN(c1.Num_cajon + 1) "
        "FROM Cajones c1 WITH (UPDLOCK, HOLDLOCK) "
        "WHERE c1.Zona_Id = @zonaId AND c1.Num_cajon > 0 "
        "AND NOT EXISTS (SELECT 1 FROM Cajones c2 WITH (UPDLOCK, HOLDLOCK) "
        "WHERE c2.Zona_Id = @zonaId AND c2.Num_cajon = c1.Num_cajon + 1)), "
        "(SELECT ISNULL(MAX(Num_cajon), 0) + 1 FROM Cajones WITH (UPDLOCK, HOLDLOCK) "
        "WHERE Zona_Id = @zonaId)) END; "
        "INSERT INTO Cajones (Num_cajon, Estado, Zona_Id, Admin_Id, Seccion, Fila) "
        "VALUES (@numero, 'Libre', @zonaId, ?, ?, ?); "
        "COMMIT TRANSACTION; "
        "SELECT @numero; "
        "END TRY "
        "BEGIN CATCH "
        "IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION; "
        "THROW; "
        "END CATCH;";

    if (!consulta.preparar(sql)) {
        ultimoError = consulta.getUltimoError();
        return false;
    }
    consulta.bindTexto(1, zona);
    consulta.bindEntero(2, idAdmin);
    consulta.bindTexto(3, seccion);
    consulta.bindEntero(4, fila);
    if (!consulta.ejecutar()) {
        ultimoError = consulta.getUltimoError();
        return false;
    }
    if (!consulta.siguiente()) {
        ultimoError = consulta.getUltimoError().empty()
            ? "No se pudo recuperar el número del cajón agregado."
            : consulta.getUltimoError();
        return false;
    }

    numero = consulta.leerEntero(1);
    if (numero <= 0) {
        ultimoError = "La base de datos no devolvió un número válido para el nuevo cajón.";
        return false;
    }
    return true;
}

bool CajonRepository::cambiarUbicacion(int idCajon, const string& seccion, int fila) {
    ultimoError.clear();
    if (idCajon <= 0 || seccion.empty() || fila <= 0) {
        ultimoError = "Debe indicar un cajón, sección y fila válidos.";
        return false;
    }
    if (!conexion.estaConectado()) {
        ultimoError = "No existe una conexion activa con la base de datos.";
        return false;
    }

    Sentencia consulta(conexion);
    const string sql =
        "SET NOCOUNT ON; SET XACT_ABORT ON; "
        "BEGIN TRY "
        "BEGIN TRANSACTION; "
        "DECLARE @idCajon INT = ?, @estado VARCHAR(15); "
        "SELECT @estado = Estado FROM Cajones WITH (UPDLOCK, HOLDLOCK) WHERE Id_Cajon = @idCajon; "
        "IF @estado IS NULL THROW 50005, 'No existe un cajón con ese id.', 1; "
        "IF @estado = 'Ocupado' THROW 50006, 'No se puede cambiar la ubicación de un cajón ocupado.', 1; "
        "IF EXISTS (SELECT 1 FROM Beneficiario b "
        "INNER JOIN Registros r ON r.Beneficiario_Id = b.Id_Beneficiario "
        "WHERE b.Cajon_Id = @idCajon AND r.FechaHora_Salida IS NULL) "
        "THROW 50007, 'No se puede cambiar la ubicación: hay un vehículo dentro.', 1; "
        "UPDATE Cajones SET Seccion = ?, Fila = ? WHERE Id_Cajon = @idCajon; "
        "COMMIT TRANSACTION; "
        "SELECT 1; "
        "END TRY "
        "BEGIN CATCH "
        "IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION; "
        "THROW; "
        "END CATCH;";
    if (!consulta.preparar(sql)) {
        ultimoError = consulta.getUltimoError();
        return false;
    }
    consulta.bindEntero(1, idCajon);
    consulta.bindTexto(2, seccion);
    consulta.bindEntero(3, fila);
    if (!consulta.ejecutar()) {
        ultimoError = consulta.getUltimoError();
        return false;
    }
    if (!consulta.siguiente() || consulta.leerEntero(1) == 0) {
        ultimoError = consulta.getUltimoError().empty()
            ? "No existe un cajón con ese id."
            : consulta.getUltimoError();
        return false;
    }
    return true;
}

// Verificar si hay un vehiculo dentro que use este cajon
bool CajonRepository::hayVehiculoDentro(int idCajon, bool& dentro) {

    ultimoError.clear();
    dentro = false;

    if (!conexion.estaConectado()) {
        ultimoError = "No existe una conexion activa con la base de datos.";
        return false;
    }

    Sentencia consulta(conexion);

    const string sql =
        "SELECT COUNT(*) FROM Registros r "
        "INNER JOIN Beneficiario b ON r.Beneficiario_Id = b.Id_Beneficiario "
        "WHERE b.Cajon_Id = ? AND r.FechaHora_Salida IS NULL";

    if (!consulta.preparar(sql)) {
        ultimoError = consulta.getUltimoError();
        return false;
    }

    consulta.bindEntero(1, idCajon);

    if (!consulta.ejecutar() || !consulta.siguiente()) {
        ultimoError = consulta.getUltimoError();
        return false;
    }

    dentro = (consulta.leerEntero(1) > 0);
    return true;
}

// Obtener el ultimo error del repositorio.
string CajonRepository::getUltimoError() const {
    return ultimoError;
}