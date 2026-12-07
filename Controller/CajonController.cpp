#include "CajonController.h"
#include "ControllerUtil.h"

using namespace std;

// Constructor
CajonController::CajonController(CajonService& servicio, const Sesion& sesion)
    : servicio(servicio), sesion(sesion) {
}

// Consultar un cajon
ResultadoDTO CajonController::consultar(int numCajon, const string& zona, CajonDTO& cajon) {
    ResultadoDTO permiso = ctrl::exigirPersonal(sesion);
    if (!permiso.exito) {
        return permiso;
    }
    return servicio.consultar(numCajon, zona, cajon);
}

// Listar por estado
ResultadoDTO CajonController::listarPorEstado(const string& estado, vector<CajonDTO>& lista) {
    ResultadoDTO permiso = ctrl::exigirPersonal(sesion);
    if (!permiso.exito) {
        return permiso;
    }
    return servicio.listarPorEstado(estado, lista);
}

ResultadoDTO CajonController::listarTodos(vector<CajonDTO>& lista) {
    ResultadoDTO permiso = ctrl::exigirPersonal(sesion);
    if (!permiso.exito) return permiso;
    return servicio.listarTodos(lista);
}

ResultadoDTO CajonController::listarZonas(vector<ZonaDTO>& zonas) {
    ResultadoDTO permiso = ctrl::exigirPersonal(sesion);
    if (!permiso.exito) return permiso;
    return servicio.listarZonas(zonas);
}

ResultadoDTO CajonController::agregar(const string& zona, const string& seccion, int fila) {
    ResultadoDTO permiso = ctrl::exigirAdmin(sesion);
    if (!permiso.exito) return permiso;
    return servicio.agregar(zona, seccion, fila, sesion.getIdCuenta());
}

ResultadoDTO CajonController::cambiarUbicacion(int idCajon, const string& seccion, int fila) {
    ResultadoDTO permiso = ctrl::exigirAdmin(sesion);
    if (!permiso.exito) return permiso;
    return servicio.cambiarUbicacion(idCajon, seccion, fila);
}

// Resumen por estado
ResultadoDTO CajonController::resumen(int& libres, int& ocupados, int& deshabilitados) {
    ResultadoDTO permiso = ctrl::exigirPersonal(sesion);
    if (!permiso.exito) {
        return permiso;
    }
    return servicio.resumen(libres, ocupados, deshabilitados);
}

// Deshabilitar o habilitar un cajon
ResultadoDTO CajonController::cambiarEstado(int numCajon, const string& zona, const string& nuevoEstado) {
    ResultadoDTO permiso = ctrl::exigirAdmin(sesion);
    if (!permiso.exito) {
        return permiso;
    }
    return servicio.cambiarEstado(numCajon, zona, nuevoEstado);
}