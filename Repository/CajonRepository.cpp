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
    "ISNULL(z.Nombre_Zona, '') "
    "FROM Cajones c "
    "LEFT JOIN Zonas z ON c.Zona_Id = z.Id_Zona ";

// Llena un CajonDTO con la fila actual de la sentencia
static CajonDTO leerCajon(Sentencia& consulta) {
    CajonDTO c;
    c.idCajon  = consulta.leerTexto(1);
    c.numCajon = consulta.leerTexto(2);
    c.estado   = consulta.leerTexto(3);
    c.zona     = consulta.leerTexto(4);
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