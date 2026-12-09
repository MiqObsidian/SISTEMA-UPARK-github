#include "BeneficiarioController.h"
#include "ControllerUtil.h"

using namespace std;

// Constructor
BeneficiarioController::BeneficiarioController(BeneficiarioService& beneficiarios, VehiculoService& vehiculos, const Sesion& sesion)
    : beneficiarios(beneficiarios), vehiculos(vehiculos), sesion(sesion) {
}

// Alta
ResultadoDTO BeneficiarioController::registrar(const BeneficiarioDTO& datos) {
    ResultadoDTO permiso = ctrl::exigirAdmin(sesion);
    if (!permiso.exito) {
        return permiso;
    }
    return beneficiarios.registrar(datos);
}

ResultadoDTO BeneficiarioController::registrar(const BeneficiarioDTO& datos, const string& contrasena) {
    ResultadoDTO permiso = ctrl::exigirAdmin(sesion);
    if (!permiso.exito) {
        return permiso;
    }
    return beneficiarios.registrar(datos, contrasena);
}

// Actualizar datos personales
ResultadoDTO BeneficiarioController::actualizar(const BeneficiarioDTO& datos) {
    ResultadoDTO permiso = ctrl::exigirAdmin(sesion);
    if (!permiso.exito) {
        return permiso;
    }
    return beneficiarios.actualizar(datos);
}

// Renovar el periodo de autorizacion
ResultadoDTO BeneficiarioController::renovarPeriodo(const string& identificador, const string& periodo,
                                                    const string& inicio, const string& fin) {
    ResultadoDTO permiso = ctrl::exigirAdmin(sesion);
    if (!permiso.exito) {
        return permiso;
    }
    return beneficiarios.renovarPeriodo(identificador, periodo, inicio, fin);
}

// Baja
ResultadoDTO BeneficiarioController::darDeBaja(const string& identificador) {
    ResultadoDTO permiso = ctrl::exigirAdmin(sesion);
    if (!permiso.exito) {
        return permiso;
    }
    return beneficiarios.darDeBaja(identificador);
}

// Reactivar
ResultadoDTO BeneficiarioController::reactivar(const string& identificador) {
    ResultadoDTO permiso = ctrl::exigirAdmin(sesion);
    if (!permiso.exito) {
        return permiso;
    }
    return beneficiarios.reactivar(identificador);
}

// Listar todos
ResultadoDTO BeneficiarioController::listar(vector<BeneficiarioDTO>& lista) {
    ResultadoDTO permiso = ctrl::exigirAdmin(sesion);
    if (!permiso.exito) {
        return permiso;
    }
    return beneficiarios.listar(lista);
}

// Consultar uno
ResultadoDTO BeneficiarioController::consultar(const string& identificador, BeneficiarioDTO& beneficiario) {
    ResultadoDTO permiso = ctrl::exigirPersonal(sesion);
    if (!permiso.exito) {
        return permiso;
    }
    return beneficiarios.consultar(identificador, beneficiario);
}

// Vehiculos de un beneficiario
ResultadoDTO BeneficiarioController::periodoVigente(const string& identificador, bool& vigente) {
    ResultadoDTO permiso = ctrl::exigirPersonal(sesion);
    if (!permiso.exito) {
        return permiso;
    }
    return beneficiarios.periodoVigente(identificador, vigente);
}

ResultadoDTO BeneficiarioController::consultarVehiculos(const string& identificador, vector<VehiculoDTO>& lista) {
    ResultadoDTO permiso = ctrl::exigirPersonal(sesion);
    if (!permiso.exito) {
        return permiso;
    }
    return vehiculos.consultar(identificador, lista);
}

// Registrar un vehiculo
ResultadoDTO BeneficiarioController::registrarVehiculo(const string& identificador, const VehiculoDTO& datos) {
    ResultadoDTO permiso = ctrl::exigirPersonal(sesion);
    if (!permiso.exito) {
        return permiso;
    }
    return vehiculos.registrar(identificador, datos);
}

// Modificar un vehiculo
ResultadoDTO BeneficiarioController::actualizarVehiculo(const string& identificador, const VehiculoDTO& datos) {
    ResultadoDTO permiso = ctrl::exigirPersonal(sesion);
    if (!permiso.exito) {
        return permiso;
    }
    return vehiculos.actualizar(identificador, datos);
}

// Cambiar el cajon asignado
ResultadoDTO BeneficiarioController::cambiarCajon(const string& identificador, int numCajon, const string& zona) {
    ResultadoDTO permiso = ctrl::exigirAdmin(sesion);
    if (!permiso.exito) {
        return permiso;
    }
    return beneficiarios.cambiarCajon(identificador, numCajon, zona);
}