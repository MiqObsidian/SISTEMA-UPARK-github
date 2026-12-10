#include "Aplicacion.h"

using namespace std;

// Constructor: la lista respeta el orden de declaracion del .h
Aplicacion::Aplicacion()
    : repoBeneficiarios(bd),
      repoVehiculos(bd),
      repoCajones(bd),
      repoRegistros(bd),
      repoCuentas(bd),
      repoIncidencias(bd),
      accesoService(repoBeneficiarios, repoVehiculos, repoRegistros),
      authService(repoCuentas),
      beneficiarioService(repoBeneficiarios, repoRegistros),
      vehiculoService(repoBeneficiarios, repoVehiculos),
      cajonService(repoCajones),
      incidenciaService(repoIncidencias),
      dashboardService(repoRegistros, repoCajones, repoIncidencias),
      authController(authService, sesion),
      accesoController(accesoService, sesion),
      beneficiarioController(beneficiarioService, vehiculoService, sesion),
      cajonController(cajonService, sesion),
      incidenciaController(incidenciaService, sesion),
      dashboardController(dashboardService, sesion) {
}

// Conectar con la base de datos
bool Aplicacion::iniciar() {
    return bd.conectar();
}

string Aplicacion::getUltimoError() const {
    return bd.getUltimoError();
}

AuthController& Aplicacion::auth() {
    return authController;
}

AccesoController& Aplicacion::acceso() {
    return accesoController;
}

BeneficiarioController& Aplicacion::beneficiarios() {
    return beneficiarioController;
}

CajonController& Aplicacion::cajones() {
    return cajonController;
}

IncidenciaController& Aplicacion::incidencias() {
    return incidenciaController;
}

DashboardController& Aplicacion::dashboard() {
    return dashboardController;
}