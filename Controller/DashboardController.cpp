#include "DashboardController.h"
#include "ControllerUtil.h"

using namespace std;

// Constructor
DashboardController::DashboardController(DashboardService& servicio, const Sesion& sesion)
    : servicio(servicio), sesion(sesion) {
}

// Resumen del dia
ResultadoDTO DashboardController::resumen(ResumenDTO& resumen) {
    ResultadoDTO permiso = ctrl::exigirPersonal(sesion);
    if (!permiso.exito) {
        return permiso;
    }
    return servicio.resumen(resumen);
}

// Ultimos movimientos
ResultadoDTO DashboardController::ultimosMovimientos(int cantidad, vector<MovimientoDTO>& lista) {
    ResultadoDTO permiso = ctrl::exigirPersonal(sesion);
    if (!permiso.exito) {
        return permiso;
    }
    return servicio.ultimosMovimientos(cantidad, lista);
}