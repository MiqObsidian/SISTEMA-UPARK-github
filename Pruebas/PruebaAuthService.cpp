#include <iostream>
#include "../Database/ConexionBD.h"
#include "../Repository/CuentaRepository.h"
#include "../Service/AuthService.h"

using namespace std;

void mostrar(const string& titulo, const ResultadoDTO& r) {
    cout << titulo << ": " << (r.exito ? "OK" : "FALLO") << " - " << r.mensaje << endl;
}

int main() {
    ConexionBD bd;

    if (!bd.conectar()) {
        cout << "Error de conexion:" << endl << bd.getUltimoError() << endl;
        return 1;
    }

    CuentaRepository cuentas(bd);
    AuthService servicio(cuentas);
    CuentaDTO cuenta;

    mostrar("1. Asignar contrasena admin", servicio.establecerContrasena(1, "Admin1234"));
    mostrar("2. Asignar contrasena operador", servicio.establecerContrasena(2, "Oper12345"));
    mostrar("3. Contrasena muy corta", servicio.establecerContrasena(1, "abc"));

    ResultadoDTO r = servicio.iniciarSesion("admin1", "Admin1234", cuenta);
    mostrar("4. Login admin", r);
    cout << "   Rol: " << r.dato << " | " << cuenta.nombre << " " << cuenta.apellido
         << " | Hash expuesto: " << (cuenta.contrasenaHash.empty() ? "no" : "SI") << endl;

    r = servicio.iniciarSesion("oper1", "Oper12345", cuenta);
    mostrar("5. Login operador", r);
    cout << "   Rol: " << r.dato << " | Turno: " << cuenta.turno << endl;

    mostrar("6. Contrasena incorrecta", servicio.iniciarSesion("admin1", "Incorrecta1", cuenta));
    mostrar("7. Usuario inexistente", servicio.iniciarSesion("noexiste", "Admin1234", cuenta));
    mostrar("8. Datos vacios", servicio.iniciarSesion("", "", cuenta));

    mostrar("9. Cambio con actual incorrecta", servicio.cambiarContrasena("admin1", "Mala12345", "Nueva12345"));
    mostrar("10. Cambio correcto", servicio.cambiarContrasena("admin1", "Admin1234", "Nueva12345"));
    mostrar("11. Login con la nueva", servicio.iniciarSesion("admin1", "Nueva12345", cuenta));
    mostrar("12. Login con la anterior", servicio.iniciarSesion("admin1", "Admin1234", cuenta));

    // Restaurar para poder repetir la prueba
    servicio.establecerContrasena(1, "Admin1234");

    bd.desconectar();
    return 0;
}