#pragma once
// Datos que viajan entre la View y los Controllers. Sin SQL ni lógica de negocio.
#include <QDate>
#include <QString>
#include <QVector>

struct VehiculoView {
    int idVehiculo = 0;
    QString placa, marca, modelo;
};

struct RegistroVehiculoForm {
    QString identificador;   // boleta o número de empleado
    QString placa, marca, modelo;
};

struct BeneficiarioFila {
    int idBeneficiario = 0;
    QString identificador, nombre, correo;
    bool activo = true;
};

struct AccesoFila {
    QString tipo, identificador, placa, horaEntrada, horaSalida, fecha;
};

struct FiltrosHistorial {
    QString zona, operador, turno;   // vacío = todos
    QDate fecha;
};

enum class EstadoCajon { Disponible, Ocupado, Reservado, FueraDeServicio };

struct CajonView {
    int idCajon = 0;
    QString numero;          // "023"
    QString seccion = "A";
    int fila = 1;
    EstadoCajon estado = EstadoCajon::Disponible;
    bool registrado = true;
    QString tipo, vehiculo, placa;
    QString beneficiario, vehiculosRegistrados;
};

// ---- Dashboard / Operador ----
struct DashboardResumen {
    int vehiculosDentro = 0, entradasHoy = 0, salidasHoy = 0, cajonesDisponibles = 0;
    int cajonesOcupados = 0, solicitudesPendientes = 0, incidenciasActivas = 0;
    QString actualizacion;   // "10:45 h"
};

struct MovimientoFila {
    QString folio, placa, beneficiario, movimiento /* Entrada|Salida */, hora, cajon;
};

struct EstanciaFila {
    QString folio, placa, beneficiario, zona, cajon, entrada, transcurrido, estado;
};

struct FiltrosEstancias {
    QString placa, folio, zona;   // vacío = sin filtro
    QDate fecha;
};

struct BeneficiarioInfo {
    bool encontrado = false;
    QString nombre, tipo, identificador, zona, cajon;
    QString autorizacion;          // "Autorización vigente" | texto de otro estado
    bool autorizacionVigente = false;
    bool puedeIngresar = false;
    QString estadoEntrada;
    QString detalleAutorizacion;   // "Válida durante el periodo escolar 27-1."
    QVector<VehiculoView> vehiculos;
};

struct EntradaForm {
    QString identificador;
    int idVehiculo = 0;
    QString zona, cajon;
};

struct ComprobanteMovimiento {
    QString folio, beneficiario, placa, cajon, fecha, horaEntrada, horaSalida, permanencia;
};

struct EstanciaDetalle {
    bool encontrada = false;
    QString folio, estado, placa, vehiculo, beneficiario, identificador;
    QString zonaCajon, fechaEntrada, horaEntrada, transcurrido;
    QString solicitud, solicitudEstado, solicitudNota;   // solicitud de salida relacionada (opcional)
};

struct IncidenciaFila {
    QString tipo, descripcion, beneficiario, vehiculo, fechaHora, estado;
};

struct IncidenciaEstancia {
    QString folio, placa, beneficiario;
};

struct IncidenciaForm {
    QString tipo, idRegistro, descripcion;
};
