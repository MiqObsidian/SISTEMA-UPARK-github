#ifndef CONTROLLER_UTIL_H
#define CONTROLLER_UTIL_H

#include "Sesion.h"
#include "../DTO/ResultadoDTO.h"

// Verificacion de permisos compartida por los Controllers.
// Uso:  ResultadoDTO permiso = ctrl::exigirAdmin(sesion);
//       if (!permiso.exito) return permiso;
namespace ctrl {

    // Resultado de "no autorizado": distingue falta de sesion y falta de permiso
    inline ResultadoDTO sinPermiso(const Sesion& sesion) {
        ResultadoDTO r;
        r.exito = false;
        r.mensaje = sesion.estaActiva()
            ? "No tiene permiso para realizar esta accion."
            : "Debe iniciar sesion.";
        return r;
    }

    inline ResultadoDTO autorizado() {
        ResultadoDTO r;
        r.exito = true;
        return r;
    }

    inline ResultadoDTO exigirAdmin(const Sesion& sesion) {
        return sesion.esAdmin() ? autorizado() : sinPermiso(sesion);
    }

    inline ResultadoDTO exigirOperador(const Sesion& sesion) {
        return sesion.esOperador() ? autorizado() : sinPermiso(sesion);
    }

    // Admin u Operador
    inline ResultadoDTO exigirPersonal(const Sesion& sesion) {
        return (sesion.esAdmin() || sesion.esOperador()) ? autorizado() : sinPermiso(sesion);
    }

    // Cualquier sesion activa
    inline ResultadoDTO exigirSesion(const Sesion& sesion) {
        return sesion.estaActiva() ? autorizado() : sinPermiso(sesion);
    }
}

#endif