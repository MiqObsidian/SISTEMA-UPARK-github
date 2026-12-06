#include <iostream>
#include "../Controller/Aplicacion.h"

using namespace std;

void mostrar(const string& titulo, const ResultadoDTO& r) {
    cout << titulo << ": " << (r.exito ? "OK" : "FALLO") << " - " << r.mensaje << endl;
}

int main() {
    Aplicacion app;

    if (!app.iniciar()) {
        cout << "Error de conexion:" << endl << app.getUltimoError() << endl;
        return 1;
    }

    const string carlos = "2025630123";
    const string maria = "EMP-9876";

    vector<BeneficiarioDTO> beneficiarios;
    vector<VehiculoDTO> vehiculos;
    BeneficiarioDTO b;

    mostrar("1. Listar beneficiarios sin sesion", app.beneficiarios().listar(beneficiarios));

    mostrar("2. Login operador", app.auth().iniciarSesion("oper1", "Oper12345"));
    mostrar("3. Consultar beneficiario (operador)", app.beneficiarios().consultar(carlos, b));
    cout << "   " << b.nombre << " " << b.apellido << " | Cajon " << b.cajonAsignado << endl;
    mostrar("4. Listar beneficiarios (operador)", app.beneficiarios().listar(beneficiarios));
    mostrar("5. Registrar beneficiario (operador)", app.beneficiarios().registrar(b));
    mostrar("6. Vehiculos de Carlos (operador)", app.beneficiarios().consultarVehiculos(carlos, vehiculos));

    int libres = 0, ocupados = 0, deshabilitados = 0;
    mostrar("7. Resumen de cajones (operador)", app.cajones().resumen(libres, ocupados, deshabilitados));
    cout << "   Libres " << libres << " | Ocupados " << ocupados
         << " | Deshabilitados " << deshabilitados << endl;
    mostrar("8. Deshabilitar cajon (operador)", app.cajones().cambiarEstado(2, "Zona A", "Deshabilitado"));

    ResultadoDTO entrada = app.acceso().registrarEntrada(carlos, "ABC1234");
    mostrar("9. Entrada de Carlos", entrada);
    if (!entrada.exito) {
        return 1;
    }

    IncidenciaDTO inc;
    inc.tipoIncidencia = "Vehiculo no registrado";
    inc.descripcion = "Intento de ingreso con placas distintas.";
    inc.idRegistro = entrada.dato;
    inc.idOperador = "999";   // Se ignora: el controller usa el operador de la sesion

    ResultadoDTO r = app.incidencias().registrar(inc);
    mostrar("10. Registrar incidencia (operador)", r);
    int idInc = r.exito ? stoi(r.dato) : 0;

    mostrar("11. Resolver incidencia (operador)", app.incidencias().resolver(idInc));
    mostrar("12. Solicitar salida", app.acceso().solicitarSalida(carlos));
    mostrar("13. Confirmar salida", app.acceso().confirmarSalida(carlos));
    mostrar("14. Cerrar sesion", app.auth().cerrarSesion());

    mostrar("15. Login admin", app.auth().iniciarSesion("admin1", "Admin1234"));
    mostrar("16. Listar beneficiarios (admin)", app.beneficiarios().listar(beneficiarios));
    mostrar("17. Dar de baja a Maria", app.beneficiarios().darDeBaja(maria));
    mostrar("18. Reactivar a Maria", app.beneficiarios().reactivar(maria));
    mostrar("19. Deshabilitar cajon 2 (admin)", app.cajones().cambiarEstado(2, "Zona A", "Deshabilitado"));
    mostrar("20. Habilitar cajon 2 (admin)", app.cajones().cambiarEstado(2, "Zona A", "Libre"));
    mostrar("21. Resolver incidencia (admin)", app.incidencias().resolver(idInc));
    mostrar("22. Registrar incidencia (admin)", app.incidencias().registrar(inc));
    mostrar("23. Cerrar sesion", app.auth().cerrarSesion());

    return 0;
}