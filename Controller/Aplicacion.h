#ifndef APLICACION_H
#define APLICACION_H

#include <string>

#include "../Database/ConexionBD.h"
#include "../Repository/BeneficiarioRepository.h"
#include "../Repository/VehiculoRepository.h"
#include "../Repository/CajonRepository.h"
#include "../Repository/RegistroRepository.h"
#include "../Repository/CuentaRepository.h"
#include "../Repository/IncidenciaRepository.h"
#include "../Service/AccesoService.h"
#include "../Service/AuthService.h"
#include "../Service/BeneficiarioService.h"
#include "../Service/VehiculoService.h"
#include "../Service/CajonService.h"
#include "../Service/IncidenciaService.h"
#include "../Service/DashboardService.h"
#include "Sesion.h"
#include "AuthController.h"
#include "AccesoController.h"
#include "BeneficiarioController.h"
#include "CajonController.h"
#include "IncidenciaController.h"
#include "DashboardController.h"

using std::string;

/*
Punto de entrada del backend. La View crea un objeto Aplicacion, llama a
iniciar() y usa los controllers a traves de auth(), acceso(), beneficiarios(),
cajones(), incidencias() y dashboard().

El orden de los atributos importa: C++ los construye en el orden en que estan
declarados, y cada uno depende de los anteriores.
*/
class Aplicacion {
private:
    ConexionBD bd;
    Sesion sesion;

    // Repositories
    BeneficiarioRepository repoBeneficiarios;
    VehiculoRepository repoVehiculos;
    CajonRepository repoCajones;
    RegistroRepository repoRegistros;
    CuentaRepository repoCuentas;
    IncidenciaRepository repoIncidencias;

    // Services
    AccesoService accesoService;
    AuthService authService;
    BeneficiarioService beneficiarioService;
    VehiculoService vehiculoService;
    CajonService cajonService;
    IncidenciaService incidenciaService;
    DashboardService dashboardService;

    // Controllers
    AuthController authController;
    AccesoController accesoController;
    BeneficiarioController beneficiarioController;
    CajonController cajonController;
    IncidenciaController incidenciaController;
    DashboardController dashboardController;

public:
    // Constructor
    Aplicacion();

    // Contiene recursos ODBC: no se debe copiar
    Aplicacion(const Aplicacion&) = delete;
    Aplicacion& operator=(const Aplicacion&) = delete;

    // Conecta con la base de datos. Devuelve false si no se pudo.
    bool iniciar();
    string getUltimoError() const;

    // Controllers que usa la View
    AuthController& auth();
    AccesoController& acceso();
    BeneficiarioController& beneficiarios();
    CajonController& cajones();
    IncidenciaController& incidencias();
    DashboardController& dashboard();
};

#endif