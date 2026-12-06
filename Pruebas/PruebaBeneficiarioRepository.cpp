#include <iostream>
#include "../Database/ConexionBD.h"
#include "../Repository/BeneficiarioRepository.h"

using namespace std;

int main() {
    ConexionBD bd;

    if (!bd.conectar()) {
        cout << "Error de conexion:" << endl << bd.getUltimoError() << endl;
        return 1;
    }

    BeneficiarioRepository repo(bd);

    // 1. obtenerTodos
    vector<BeneficiarioDTO> todos = repo.obtenerTodos();
    cout << "Total: " << todos.size() << endl;
    if (todos.empty() && !repo.getUltimoError().empty()) {
        cout << repo.getUltimoError() << endl;
    }

    // 2. buscarPorIdentificador
    BeneficiarioDTO b;
    if (repo.buscarPorIdentificador("2025630123", b)) {
        cout << b.nombre << " " << b.apellido
             << " | " << b.tipoBeneficiario
             << " | Cajon " << b.cajonAsignado
             << " | " << b.areaEstacionamiento << endl;
    } else {
        cout << "No encontrado: " << repo.getUltimoError() << endl;
    }

    // 3. Identificador inexistente (debe fallar con mensaje)
    if (!repo.buscarPorIdentificador("0000000000", b)) {
        cout << "Esperado: " << repo.getUltimoError() << endl;
    }

        // 4. insertar
    BeneficiarioDTO nuevo;
    nuevo.nombre = "Maria";
    nuevo.apellido = "Gomez";
    nuevo.periodoAutorizacion = "2026-2027";
    nuevo.tipoBeneficiario = "Docente";
    nuevo.correo = "maria@ipn.mx";
    nuevo.estado = "1";
    nuevo.telefono = "5533333333";
    nuevo.cajonAsignado = "2";
    nuevo.areaEstacionamiento = "Zona A";
    nuevo.identificadorInstitucional = "EMP001";

    int idNuevo = 0;
    if (repo.insertar(nuevo, idNuevo)) {
        cout << "Insertado con id: " << idNuevo << endl;
    } else {
        cout << "Error al insertar: " << repo.getUltimoError() << endl;
    }

    // 5. actualizar
    nuevo.idBeneficiario = to_string(idNuevo);
    nuevo.telefono = "5544444444";
    cout << (repo.actualizar(nuevo) ? "Actualizado." : "Error: " + repo.getUltimoError()) << endl;

    // 6. insertar con cajon inexistente (debe fallar sin dejar datos)
    nuevo.cajonAsignado = "99";
    if (!repo.insertar(nuevo, idNuevo)) {
        cout << "Esperado: " << repo.getUltimoError() << endl;
    }

    bd.desconectar();
    return 0;
}