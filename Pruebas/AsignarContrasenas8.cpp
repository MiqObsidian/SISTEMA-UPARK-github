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

    mostrar("1. Login admin", app.auth().iniciarSesion("admin1", "Admin1234"));
    mostrar("2. Contrasena de admin1", app.auth().restablecerContrasena(1, "Admin123"));
    mostrar("3. Contrasena de oper1", app.auth().restablecerContrasena(2, "Oper1234"));
    app.auth().cerrarSesion();

    return 0;
}