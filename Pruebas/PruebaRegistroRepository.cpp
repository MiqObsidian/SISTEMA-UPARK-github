#include <iostream>
#include "../Database/ConexionBD.h"
#include "../Repository/RegistroRepository.h"
#include "../Repository/CajonRepository.h"

using namespace std;

int main() {
    ConexionBD bd;

    if (!bd.conectar()) {
        cout << "Error de conexion:" << endl << bd.getUltimoError() << endl;
        return 1;
    }

    RegistroRepository repo(bd);
    CajonRepository cajones(bd);
    CajonDTO c;
    int idRegistro = 0;

    // 1. entrada del vehiculo 1 con el operador 2
    if (repo.registrarEntrada(1, 2, idRegistro)) {
        cout << "Entrada registrada. Id: " << idRegistro << endl;
    } else {
        cout << "Error: " << repo.getUltimoError() << endl;
        return 1;
    }
    cajones.buscarPorId(1, c);
    cout << "Cajon 1: " << c.estado << " (debe ser Ocupado)" << endl;

    // 2. segundo vehiculo del mismo beneficiario (debe fallar)
    int otro = 0;
    if (!repo.registrarEntrada(2, 2, otro)) {
        cout << "Esperado (ya dentro): " << repo.getUltimoError() << endl;
    }

    // 3. vehiculo inexistente (debe fallar)
    if (!repo.registrarEntrada(999, 2, otro)) {
        cout << "Esperado (no existe): " << repo.getUltimoError() << endl;
    }

    // 4. vehiculos dentro
    vector<RegistroDTO> dentro = repo.obtenerVehiculosDentro();
    cout << "\n--- Dentro (" << dentro.size() << ") ---" << endl;
    for (const RegistroDTO& r : dentro) {
        cout << r.placa << " | " << r.nombreBeneficiario << " | Cajon " << r.numCajon
             << " | Entrada " << r.fechaHoraEntrada << " | Solicitud " << r.solicitudSalida << endl;
    }

    // 5. solicitar y confirmar salida
    cout << (repo.solicitarSalida(idRegistro) ? "Solicitud registrada." : "Error: " + repo.getUltimoError()) << endl;
    cout << (repo.registrarSalida(idRegistro) ? "Salida registrada." : "Error: " + repo.getUltimoError()) << endl;
    cajones.buscarPorId(1, c);
    cout << "Cajon 1: " << c.estado << " (debe ser Libre)" << endl;

    // 6. confirmar de nuevo (debe fallar)
    if (!repo.registrarSalida(idRegistro)) {
        cout << "Esperado (ya salio): " << repo.getUltimoError() << endl;
    }

    // 7. historial
    vector<RegistroDTO> historial = repo.obtenerHistorialPorBeneficiario(1);
    cout << "\n--- Historial de Carlos (" << historial.size() << ") ---" << endl;
    for (const RegistroDTO& r : historial) {
        cout << r.placa << " | " << r.fechaHoraEntrada << " -> "
             << (r.fechaHoraSalida.empty() ? "(dentro)" : r.fechaHoraSalida)
             << " | " << r.tiempoMinutos << " min" << endl;
    }

    bd.desconectar();
    return 0;
}