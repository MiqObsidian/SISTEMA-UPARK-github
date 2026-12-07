#include <iostream>
#include "../Controller/Aplicacion.h"

using namespace std;

void mostrar(const string& titulo, const ResultadoDTO& r) {
    cout << titulo << ": " << (r.exito ? "OK" : "FALLO") << " - " << r.mensaje;
    if (!r.dato.empty()) {
        cout << " [" << r.dato << "]";
    }
    cout << endl;
}

int main() {
    Aplicacion app;

    if (!app.iniciar()) {
        cout << "Error de conexion:" << endl << app.getUltimoError() << endl;
        return 1;
    }

    mostrar("1. Intento fallido 1", app.auth().iniciarSesion("admin1", "Mala12345"));
    mostrar("2. Intento fallido 2", app.auth().iniciarSesion("admin1", "Mala12345"));
    mostrar("3. Intento fallido 3", app.auth().iniciarSesion("admin1", "Mala12345"));
    mostrar("4. Contrasena correcta con bloqueo vigente", app.auth().iniciarSesion("admin1", "Admin1234"));
    mostrar("5. Mayusculas con bloqueo vigente", app.auth().iniciarSesion("ADMIN1", "Admin1234"));
    cout << "   Segundos de bloqueo: " << app.auth().segundosBloqueo("admin1") << endl;

    mostrar("6. Otro usuario no se ve afectado", app.auth().iniciarSesion("oper1", "Oper12345"));
    app.auth().cerrarSesion();

    // Un acceso correcto reinicia el contador
    mostrar("7. oper1 fallo 1", app.auth().iniciarSesion("oper1", "Mala12345"));
    mostrar("8. oper1 fallo 2", app.auth().iniciarSesion("oper1", "Mala12345"));
    mostrar("9. oper1 correcto (reinicia el contador)", app.auth().iniciarSesion("oper1", "Oper12345"));
    app.auth().cerrarSesion();

    mostrar("10. oper1 fallo 1", app.auth().iniciarSesion("oper1", "Mala12345"));
    mostrar("11. oper1 fallo 2", app.auth().iniciarSesion("oper1", "Mala12345"));
    mostrar("12. oper1 correcto tras 2 fallos", app.auth().iniciarSesion("oper1", "Oper12345"));
    app.auth().cerrarSesion();

    return 0;
}