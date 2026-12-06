#include "AccesoController.h"
#include "ControllerUtil.h"

using namespace std;

// Constructor
AccesoController::AccesoController(AccesoService& servicio, const Sesion& sesion)
    : servicio(servicio), sesion(sesion) {
}

// Registrar entrada
ResultadoDTO AccesoController::registrarEntrada(const string& identificador, const string& placa) {

    ResultadoDTO permiso = ctrl::exigirOperador(sesion);
    if (!permiso.exito) {
        return permiso;
    }

    return servicio.registrarEntrada(identificador, placa, sesion.getIdCuenta());
}

// Solicitar salida (no requiere sesion)
ResultadoDTO AccesoController::solicitarSalida(const string& identificador) {
    return servicio.solicitarSalida(identificador);
}

// Confirmar salida
ResultadoDTO AccesoController::confirmarSalida(const string& identificador) {

    ResultadoDTO permiso = ctrl::exigirOperador(sesion);
    if (!permiso.exito) {
        return permiso;
    }

    return servicio.confirmarSalida(identificador);
}

// Vehiculos dentro
ResultadoDTO AccesoController::consultarVehiculosDentro(vector<RegistroDTO>& lista) {

    ResultadoDTO permiso = ctrl::exigirPersonal(sesion);
    if (!permiso.exito) {
        return permiso;
    }

    return servicio.consultarVehiculosDentro(lista);
}

// Historial
ResultadoDTO AccesoController::consultarHistorial(const string& identificador, vector<RegistroDTO>& lista) {

    ResultadoDTO permiso = ctrl::exigirAdmin(sesion);
    if (!permiso.exito) {
        return permiso;
    }

    return servicio.consultarHistorial(identificador, lista);
}