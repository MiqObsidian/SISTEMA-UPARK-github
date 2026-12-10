#include <iostream>
#include "../Database/ConexionBD.h"
#include "../Repository/VehiculoRepository.h"

using namespace std;

int main() {
    ConexionBD bd;

    if (!bd.conectar()) {
        cout << "Error de conexion:" << endl << bd.getUltimoError() << endl;
        return 1;
    }

    VehiculoRepository repo(bd);

    // 1. contar (debe ser 1 la primera vez)
    cout << "Vehiculos de Carlos: " << repo.contarPorBeneficiario(1) << endl;

    // 2. insertar dos vehiculos
    VehiculoDTO v;
    v.idBeneficiario = "1";
    v.marca = "Toyota";
    v.modelo = "Yaris";
    v.color = "Azul";
    v.tipo = "Sedan";

    int id = 0;
    v.placa = "XYZ0001";
    cout << (repo.insertar(v, id) ? "Insertado id: " + to_string(id) : "Error: " + repo.getUltimoError()) << endl;

    v.placa = "XYZ0002";
    cout << (repo.insertar(v, id) ? "Insertado id: " + to_string(id) : "Error: " + repo.getUltimoError()) << endl;

    // 3. cuarto vehiculo: debe fallar por el limite
    v.placa = "XYZ0003";
    if (!repo.insertar(v, id)) {
        cout << "Esperado (limite): " << repo.getUltimoError() << endl;
    }

    // 4. beneficiario inexistente: debe fallar
    v.idBeneficiario = "999";
    if (!repo.insertar(v, id)) {
        cout << "Esperado (no existe): " << repo.getUltimoError() << endl;
    }

    // 5. listar
    vector<VehiculoDTO> lista = repo.obtenerPorBeneficiario(1);
    cout << "\n--- Vehiculos de Carlos (" << lista.size() << ") ---" << endl;
    for (const VehiculoDTO& x : lista) {
        cout << x.placa << " | " << x.marca << " " << x.modelo
             << " | " << x.color << " | " << x.tipo << endl;
    }

    bd.desconectar();
    return 0;
}