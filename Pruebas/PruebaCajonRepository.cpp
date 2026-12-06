#include <iostream>
#include "../Database/ConexionBD.h"
#include "../Repository/CajonRepository.h"

using namespace std;

int main() {
    ConexionBD bd;

    if (!bd.conectar()) {
        cout << "Error de conexion:" << endl << bd.getUltimoError() << endl;
        return 1;
    }

    CajonRepository repo(bd);
    CajonDTO c;

    // 1. buscarPorId
    if (repo.buscarPorId(1, c)) {
        cout << "Cajon " << c.numCajon << " | " << c.estado << " | " << c.zona << endl;
    } else {
        cout << "Error: " << repo.getUltimoError() << endl;
    }

    // 2. buscarPorNumeroYZona
    if (repo.buscarPorNumeroYZona(2, "Zona A", c)) {
        cout << "Id " << c.idCajon << " | " << c.estado << endl;
    } else {
        cout << "Error: " << repo.getUltimoError() << endl;
    }

    // 3. cambiarEstado a Ocupado y verificar
    cout << (repo.cambiarEstado(1, "Ocupado") ? "Cambiado a Ocupado." : "Error: " + repo.getUltimoError()) << endl;
    repo.buscarPorId(1, c);
    cout << "Estado ahora: " << c.estado << endl;

    // 4. listarPorEstado
    vector<CajonDTO> ocupados = repo.listarPorEstado("Ocupado");
    cout << "Ocupados: " << ocupados.size() << endl;

    // 5. volver a Libre
    cout << (repo.cambiarEstado(1, "Libre") ? "Cambiado a Libre." : "Error: " + repo.getUltimoError()) << endl;

    // 6. estado invalido (debe fallar)
    if (!repo.cambiarEstado(1, "Roto")) {
        cout << "Esperado (estado): " << repo.getUltimoError() << endl;
    }

    // 7. cajon inexistente (debe fallar)
    if (!repo.cambiarEstado(999, "Libre")) {
        cout << "Esperado (no existe): " << repo.getUltimoError() << endl;
    }

    bd.desconectar();
    return 0;
}