#include <iostream>
#include "../Database/ConexionBD.h"
#include "../Repository/CuentaRepository.h"
#include "../Repository/BeneficiarioRepository.h"
#include "../Repository/VehiculoRepository.h"
#include "../Repository/RegistroRepository.h"
#include "../Service/AuthService.h"
#include "../Service/AccesoService.h"
#include "../Controller/Sesion.h"
#include "../Controller/AuthController.h"
#include "../Controller/AccesoController.h"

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

    CuentaRepository repoCuentas(bd);
    BeneficiarioRepository repoBeneficiarios(bd);
    VehiculoRepository repoVehiculos(bd);
    RegistroRepository repoRegistros(bd);

    AuthService authService(repoCuentas);
    AccesoService accesoService(repoBeneficiarios, repoVehiculos, repoRegistros);

    Sesion sesion;
    AuthController auth(authService, sesion);
    AccesoController acceso(accesoService, sesion);

    const string carlos = "2025630123";
    vector<RegistroDTO> lista;

    mostrar("1. Entrada sin sesion", acceso.registrarEntrada(carlos, "ABC1234"));
    mostrar("2. Login con contrasena incorrecta", auth.iniciarSesion("oper1", "Incorrecta1"));

    mostrar("3. Login operador", auth.iniciarSesion("oper1", "Oper12345"));
    cout << "   Sesion: " << sesion.getNombreCompleto() << " | " << sesion.getRol() << endl;

    mostrar("4. Login con sesion activa", auth.iniciarSesion("admin1", "Admin1234"));
    mostrar("5. Entrada con operador", acceso.registrarEntrada(carlos, "ABC1234"));
    mostrar("6. Historial (operador)", acceso.consultarHistorial(carlos, lista));

    mostrar("7. Cerrar sesion", auth.cerrarSesion());
    mostrar("8. Cerrar sesion repetido", auth.cerrarSesion());

    mostrar("9. Solicitar salida (sin sesion)", acceso.solicitarSalida(carlos));
    mostrar("10. Confirmar salida sin sesion", acceso.confirmarSalida(carlos));

    mostrar("11. Login admin", auth.iniciarSesion("admin1", "Admin1234"));
    cout << "   Sesion: " << sesion.getNombreCompleto() << " | " << sesion.getRol() << endl;
    mostrar("12. Confirmar salida con admin", acceso.confirmarSalida(carlos));
    mostrar("13. Vehiculos dentro (admin)", acceso.consultarVehiculosDentro(lista));
    mostrar("14. Historial de Carlos (admin)", acceso.consultarHistorial(carlos, lista));
    mostrar("15. Cerrar sesion", auth.cerrarSesion());

    mostrar("16. Login operador", auth.iniciarSesion("oper1", "Oper12345"));
    mostrar("17. Confirmar salida con operador", acceso.confirmarSalida(carlos));
    mostrar("18. Vehiculos dentro (operador)", acceso.consultarVehiculosDentro(lista));
    mostrar("19. Cambiar contrasena con la actual incorrecta", auth.cambiarContrasena("Mala12345", "Oper54321"));
    mostrar("20. Cambiar contrasena", auth.cambiarContrasena("Oper12345", "Oper54321"));
    mostrar("21. Cerrar sesion", auth.cerrarSesion());
    mostrar("22. Login con la nueva contrasena", auth.iniciarSesion("oper1", "Oper54321"));
    mostrar("23. Restablecer contrasena (operador)", auth.restablecerContrasena(2, "Oper12345"));
    auth.cerrarSesion();

    // Restaurar la contrasena del operador para poder repetir la prueba
    mostrar("24. Login admin", auth.iniciarSesion("admin1", "Admin1234"));
    mostrar("25. Restablecer contrasena del operador", auth.restablecerContrasena(2, "Oper12345"));
    auth.cerrarSesion();

    bd.desconectar();
    return 0;
}