#include <iostream>
#include "../Database/ConexionBD.h"
#include "../Repository/CuentaRepository.h"

using namespace std;

int main() {
    ConexionBD bd;

    if (!bd.conectar()) {
        cout << "Error de conexion:" << endl << bd.getUltimoError() << endl;
        return 1;
    }

    CuentaRepository repo(bd);
    CuentaDTO c;

    // 1. admin
    if (repo.buscarPorUsuario("admin1", c)) {
        cout << c.idCuenta << " | " << c.nombre << " " << c.apellido
             << " | " << c.rol << " | Nivel " << c.nivelAcceso
             << " | Hash " << c.contrasenaHash << endl;
    } else {
        cout << "Error: " << repo.getUltimoError() << endl;
    }

    // 2. operador
    if (repo.buscarPorUsuario("oper1", c)) {
        cout << c.idCuenta << " | " << c.nombre << " " << c.apellido
             << " | " << c.rol << " | Turno " << c.turno << endl;
    } else {
        cout << "Error: " << repo.getUltimoError() << endl;
    }

    // 3. usuario inexistente (debe fallar)
    if (!repo.buscarPorUsuario("noexiste", c)) {
        cout << "Esperado (usuario): " << repo.getUltimoError() << endl;
    }

    // 4. actualizar hash y verificar
    cout << (repo.actualizarContrasenaHash(1, "hash_nuevo") ? "Hash actualizado." : "Error: " + repo.getUltimoError()) << endl;
    repo.buscarPorUsuario("admin1", c);
    cout << "Hash ahora: " << c.contrasenaHash << endl;

    // 5. restaurar el hash original
    repo.actualizarContrasenaHash(1, "hash_de_prueba");

    // 6. cuenta inexistente (debe fallar)
    if (!repo.actualizarContrasenaHash(999, "x")) {
        cout << "Esperado (id): " << repo.getUltimoError() << endl;
    }

    // 7. el beneficiario (cuenta 3, sin usuario) no debe aparecer como login
    if (!repo.buscarPorUsuario("", c)) {
        cout << "Esperado (sin login): " << repo.getUltimoError() << endl;
    }

    bd.desconectar();
    return 0;
}