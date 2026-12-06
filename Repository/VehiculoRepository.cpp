#include "VehiculoRepository.h"
#include "../Database/Sentencia.h"

using namespace std;

// Constructor
VehiculoRepository::VehiculoRepository(ConexionBD& conexion)
    : conexion(conexion) {
}

// Insertar un vehiculo validando el limite de 3 por beneficiario
bool VehiculoRepository::insertar(const VehiculoDTO& vehiculo, int& idGenerado) {

    ultimoError.clear();

    if (!conexion.estaConectado()) {
        ultimoError = "No existe una conexion activa con la base de datos.";
        return false;
    }

    int idBeneficiario = 0;
    try {
        idBeneficiario = stoi(vehiculo.idBeneficiario);
    } catch (...) {
        ultimoError = "El id del beneficiario no es valido.";
        return false;
    }

    Sentencia consulta(conexion);

    // UPDLOCK bloquea la fila del beneficiario durante la transaccion,
    // asi dos inserciones simultaneas no pueden superar el limite.
    const string sql =
        "SET NOCOUNT ON; "
        "SET XACT_ABORT ON; "
        "BEGIN TRAN; "
        "IF NOT EXISTS (SELECT 1 FROM Beneficiario WITH (UPDLOCK) "
        "WHERE Id_Beneficiario = ?) "                                               // 1
        "THROW 50002, 'El beneficiario no existe.', 1; "
        "IF (SELECT COUNT(*) FROM Vehiculo WHERE Beneficiario_Id = ?) >= 3 "        // 2
        "THROW 50003, 'El beneficiario ya tiene 3 vehiculos registrados.', 1; "
        "INSERT INTO Vehiculo (Placas, Beneficiario_Id, Fabricante, Modelo, "
        "Color, Tipo, Estatus) "
        "VALUES (?, ?, ?, ?, ?, ?, 1); "                                            // 3 a 8
        "DECLARE @id INT = SCOPE_IDENTITY(); "
        "COMMIT; "
        "SELECT @id;";

    if (!consulta.preparar(sql)) {
        ultimoError = consulta.getUltimoError();
        return false;
    }

    consulta.bindEntero(1, idBeneficiario);
    consulta.bindEntero(2, idBeneficiario);
    consulta.bindTexto(3, vehiculo.placa);
    consulta.bindEntero(4, idBeneficiario);
    consulta.bindTexto(5, vehiculo.marca);
    consulta.bindTexto(6, vehiculo.modelo);
    consulta.bindTexto(7, vehiculo.color);
    consulta.bindTexto(8, vehiculo.tipo);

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

// Listar los vehiculos de un beneficiario
vector<VehiculoDTO> VehiculoRepository::obtenerPorBeneficiario(int idBeneficiario) {

    vector<VehiculoDTO> vehiculos;
    ultimoError.clear();

    if (!conexion.estaConectado()) {
        ultimoError = "No existe una conexion activa con la base de datos.";
        return vehiculos;
    }

    Sentencia consulta(conexion);

    const string sql =
        "SELECT "
        "CONVERT(VARCHAR(10), Id_Vehiculo), "
        "ISNULL(Placas, ''), "
        "CONVERT(VARCHAR(10), Beneficiario_Id), "
        "ISNULL(Fabricante, ''), "
        "ISNULL(Modelo, ''), "
        "ISNULL(Color, ''), "
        "ISNULL(Tipo, '') "
        "FROM Vehiculo "
        "WHERE Beneficiario_Id = ?";

    if (!consulta.preparar(sql)) {
        ultimoError = consulta.getUltimoError();
        return vehiculos;
    }

    consulta.bindEntero(1, idBeneficiario);

    if (!consulta.ejecutar()) {
        ultimoError = consulta.getUltimoError();
        return vehiculos;
    }

    while (consulta.siguiente()) {
        VehiculoDTO v;
        v.idVehiculo     = consulta.leerTexto(1);
        v.placa          = consulta.leerTexto(2);
        v.idBeneficiario = consulta.leerTexto(3);
        v.marca          = consulta.leerTexto(4);
        v.modelo         = consulta.leerTexto(5);
        v.color          = consulta.leerTexto(6);
        v.tipo           = consulta.leerTexto(7);
        vehiculos.push_back(v);
    }

    return vehiculos;
}

// Contar los vehiculos de un beneficiario
int VehiculoRepository::contarPorBeneficiario(int idBeneficiario) {

    ultimoError.clear();

    if (!conexion.estaConectado()) {
        ultimoError = "No existe una conexion activa con la base de datos.";
        return -1;
    }

    Sentencia consulta(conexion);

    if (!consulta.preparar("SELECT COUNT(*) FROM Vehiculo WHERE Beneficiario_Id = ?")) {
        ultimoError = consulta.getUltimoError();
        return -1;
    }

    consulta.bindEntero(1, idBeneficiario);

    if (!consulta.ejecutar() || !consulta.siguiente()) {
        ultimoError = consulta.getUltimoError();
        return -1;
    }

    return consulta.leerEntero(1);
}

// Modificar un vehiculo (por ejemplo, cambio de placas)
bool VehiculoRepository::actualizar(const VehiculoDTO& vehiculo) {

    ultimoError.clear();

    if (!conexion.estaConectado()) {
        ultimoError = "No existe una conexion activa con la base de datos.";
        return false;
    }

    int idVehiculo = 0;
    int idBeneficiario = 0;
    try {
        idVehiculo = stoi(vehiculo.idVehiculo);
        idBeneficiario = stoi(vehiculo.idBeneficiario);
    } catch (...) {
        ultimoError = "El id del vehiculo o del beneficiario no es valido.";
        return false;
    }

    Sentencia consulta(conexion);

    const string sql =
        "SET NOCOUNT ON; "
        "SET XACT_ABORT ON; "
        "BEGIN TRAN; "
        "IF NOT EXISTS (SELECT 1 FROM Vehiculo WITH (UPDLOCK) "
        "WHERE Id_Vehiculo = ? AND Beneficiario_Id = ?) "                           // 1, 2
        "THROW 50031, 'El vehiculo no existe o no pertenece al beneficiario.', 1; "
        "IF EXISTS (SELECT 1 FROM Registros "
        "WHERE Vehiculo_Id = ? AND FechaHora_Salida IS NULL) "                      // 3
        "THROW 50030, 'No se puede modificar un vehiculo que esta dentro del estacionamiento.', 1; "
        "UPDATE Vehiculo SET Placas = ?, Fabricante = ?, Modelo = ?, "
        "Color = ?, Tipo = ? WHERE Id_Vehiculo = ?; "                               // 4 a 9
        "COMMIT; "
        "SELECT 1;";

    if (!consulta.preparar(sql)) {
        ultimoError = consulta.getUltimoError();
        return false;
    }

    consulta.bindEntero(1, idVehiculo);
    consulta.bindEntero(2, idBeneficiario);
    consulta.bindEntero(3, idVehiculo);
    consulta.bindTexto(4, vehiculo.placa);
    consulta.bindTexto(5, vehiculo.marca);
    consulta.bindTexto(6, vehiculo.modelo);
    consulta.bindTexto(7, vehiculo.color);
    consulta.bindTexto(8, vehiculo.tipo);
    consulta.bindEntero(9, idVehiculo);

    if (!consulta.ejecutar()) {
        ultimoError = consulta.getUltimoError();
        return false;
    }

    return true;
}

// Obtener el ultimo error del repositorio.
string VehiculoRepository::getUltimoError() const {
    return ultimoError;
}