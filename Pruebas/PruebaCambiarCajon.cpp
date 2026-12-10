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
    BeneficiarioDTO b;

    mostrar("1. Cambiar cajon sin sesion", app.beneficiarios().cambiarCajon(carlos, 4, "Zona A"));
    mostrar("2. Login admin", app.auth().iniciarSesion("admin1", "Admin1234"));

    mostrar("3. Cambiar a cajon 4", app.beneficiarios().cambiarCajon(carlos, 4, "Zona A"));
    app.beneficiarios().consultar(carlos, b);
    cout << "   Cajon ahora: " << b.cajonAsignado << endl;

    mostrar("4. Mismo cajon", app.beneficiarios().cambiarCajon(carlos, 4, "Zona A"));
    mostrar("5. Cajon de otro beneficiario", app.beneficiarios().cambiarCajon(carlos, 2, "Zona A"));
    mostrar("6. Cajon inexistente", app.beneficiarios().cambiarCajon(carlos, 99, "Zona A"));
    mostrar("7. Cajon deshabilitado", app.beneficiarios().cambiarCajon(carlos, 5, "Zona A"));
    mostrar("8. Identificador inexistente", app.beneficiarios().cambiarCajon("0000000000", 4, "Zona A"));
    mostrar("9. Numero de cajon invalido", app.beneficiarios().cambiarCajon(carlos, 0, "Zona A"));

    // Con un vehiculo dentro
    app.auth().cerrarSesion();
    mostrar("10. Login operador", app.auth().iniciarSesion("oper1", "Oper12345"));

    ResultadoDTO entrada = app.acceso().registrarEntrada(carlos, "ABC1234");
    mostrar("11. Entrada de Carlos", entrada);
    if (!entrada.exito) {
        return 1;
    }

    mostrar("12. Cambio con operador", app.beneficiarios().cambiarCajon(carlos, 1, "Zona A"));

    app.auth().cerrarSesion();
    mostrar("13. Login admin", app.auth().iniciarSesion("admin1", "Admin1234"));
    mostrar("14. Cambio con vehiculo dentro", app.beneficiarios().cambiarCajon(carlos, 1, "Zona A"));

    // Salida de Carlos y regreso al cajon 1 (deja los datos como estaban)
    app.auth().cerrarSesion();
    app.auth().iniciarSesion("oper1", "Oper12345");
    app.acceso().solicitarSalida(carlos);
    app.acceso().confirmarSalida(carlos);
    app.auth().cerrarSesion();

    mostrar("15. Login admin", app.auth().iniciarSesion("admin1", "Admin1234"));
    mostrar("16. Volver al cajon 1", app.beneficiarios().cambiarCajon(carlos, 1, "Zona A"));
    app.beneficiarios().consultar(carlos, b);
    cout << "   Cajon ahora: " << b.cajonAsignado << endl;
    app.auth().cerrarSesion();

    return 0;
}