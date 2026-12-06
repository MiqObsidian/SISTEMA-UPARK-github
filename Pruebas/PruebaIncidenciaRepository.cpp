#include <iostream>
#include "../Database/ConexionBD.h"
#include "../Repository/IncidenciaRepository.h"
#include "../Repository/RegistroRepository.h"

using namespace std;

int main() {
    ConexionBD bd;

    if (!bd.conectar()) {
        cout << "Error de conexion:" << endl << bd.getUltimoError() << endl;
        return 1;
    }

    // Crear un registro para ligar la incidencia
    RegistroRepository registros(bd);
    int idRegistro = 0;
    if (!registros.registrarEntrada(1, 2, idRegistro)) {
        cout << "Error al crear registro: " << registros.getUltimoError() << endl;
        return 1;
    }
    registros.registrarSalida(idRegistro);

    IncidenciaRepository repo(bd);

    // 1. registrar
    IncidenciaDTO nueva;
    nueva.tipoIncidencia = "Vehiculo no registrado";
    nueva.descripcion = "Intento de ingreso con placas distintas.";
    nueva.idRegistro = to_string(idRegistro);
    nueva.idOperador = "2";

    int id = 0;
    if (repo.registrar(nueva, id)) {
        cout << "Incidencia registrada. Id: " << id << endl;
    } else {
        cout << "Error: " << repo.getUltimoError() << endl;
        return 1;
    }

    // 2. buscarPorId
    IncidenciaDTO i;
    if (repo.buscarPorId(id, i)) {
        cout << i.tipoIncidencia << " | " << i.estado << " | " << i.fechaCreacion
             << " | Registro " << i.idRegistro << " | Operador " << i.idOperador << endl;
    }

    // 3. listar abiertas
    cout << "Abiertas: " << repo.listarPorEstado("Abierta").size() << endl;

    // 4. resolver y verificar
    cout << (repo.cambiarEstado(id, "Resuelta") ? "Cambiada a Resuelta." : "Error: " + repo.getUltimoError()) << endl;
    repo.buscarPorId(id, i);
    cout << "Estado ahora: " << i.estado << endl;
    cout << "Resueltas: " << repo.listarPorEstado("Resuelta").size() << endl;

    // 5. registro inexistente (debe fallar)
    nueva.idRegistro = "9999";
    if (!repo.registrar(nueva, id)) {
        cout << "Esperado (registro): " << repo.getUltimoError() << endl;
    }

    // 6. operador inexistente (debe fallar)
    nueva.idRegistro = to_string(idRegistro);
    nueva.idOperador = "9999";
    if (!repo.registrar(nueva, id)) {
        cout << "Esperado (operador): " << repo.getUltimoError() << endl;
    }

    // 7. estado invalido (debe fallar)
    if (!repo.cambiarEstado(1, "Cerrada")) {
        cout << "Esperado (estado): " << repo.getUltimoError() << endl;
    }

    // 8. incidencia inexistente (debe fallar)
    if (!repo.cambiarEstado(9999, "Resuelta")) {
        cout << "Esperado (no existe): " << repo.getUltimoError() << endl;
    }

    bd.desconectar();
    return 0;
}