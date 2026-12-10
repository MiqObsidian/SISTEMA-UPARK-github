#include "IncidenciaController.h"
#include "ControllerUtil.h"

using namespace std;

// Constructor
IncidenciaController::IncidenciaController(IncidenciaService& servicio, const Sesion& sesion)
    : servicio(servicio), sesion(sesion) {
}

// Registrar una incidencia
ResultadoDTO IncidenciaController::registrar(IncidenciaDTO datos) {
    ResultadoDTO permiso = ctrl::exigirOperador(sesion);
    if (!permiso.exito) {
        return permiso;
    }

    // El operador es quien tiene la sesion iniciada
    datos.idOperador = to_string(sesion.getIdCuenta());

    return servicio.registrar(datos);
}

// Consultar una incidencia
ResultadoDTO IncidenciaController::consultar(int idIncidencia, IncidenciaDTO& incidencia) {
    ResultadoDTO permiso = ctrl::exigirPersonal(sesion);
    if (!permiso.exito) {
        return permiso;
    }
    return servicio.consultar(idIncidencia, incidencia);
}

// Listar por estado
ResultadoDTO IncidenciaController::listarPorEstado(const string& estado, vector<IncidenciaDTO>& lista) {
    ResultadoDTO permiso = ctrl::exigirPersonal(sesion);
    if (!permiso.exito) {
        return permiso;
    }
    return servicio.listarPorEstado(estado, lista);
}

// Resolver
ResultadoDTO IncidenciaController::resolver(int idIncidencia) {
    ResultadoDTO permiso = ctrl::exigirAdmin(sesion);
    if (!permiso.exito) {
        return permiso;
    }
    return servicio.resolver(idIncidencia);
}

// Reabrir
ResultadoDTO IncidenciaController::reabrir(int idIncidencia) {
    ResultadoDTO permiso = ctrl::exigirAdmin(sesion);
    if (!permiso.exito) {
        return permiso;
    }
    return servicio.reabrir(idIncidencia);
}