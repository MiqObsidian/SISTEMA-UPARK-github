#include <iostream>
#include "../Database/ConexionBD.h"
#include "../Database/Sentencia.h"

using namespace std;

int main() {
    ConexionBD bd;

    if (!bd.conectar()) {
        cout << "Error de conexion:" << endl;
        cout << bd.getUltimoError() << endl;
        return 1;
    }
    cout << "Conexion exitosa." << endl;

    // Consulta parametrizada: el ? se reemplaza con bindEntero
    Sentencia consulta(bd);

    if (!consulta.preparar("SELECT Id_Beneficiario, Nombre, Apellido FROM Beneficiario WHERE Id_Beneficiario = ?")) {
        cout << "Error al preparar:" << endl;
        cout << consulta.getUltimoError() << endl;
        return 1;
    }

    consulta.bindEntero(1, 1); // posicion 1 = primer ?, valor = 1

    if (!consulta.ejecutar()) {
        cout << "Error al ejecutar:" << endl;
        cout << consulta.getUltimoError() << endl;
        return 1;
    }

    cout << "\n--- RESULTADO ---" << endl;
    bool hayFilas = false;

    while (consulta.siguiente()) {
        hayFilas = true;
        cout << "ID: " << consulta.leerEntero(1) << endl;
        cout << "Nombre: " << consulta.leerTexto(2) << endl;
        cout << "Apellido: " << consulta.leerTexto(3) << endl;
    }

    if (!hayFilas) {
        cout << "Sin resultados para ese ID." << endl;
    }

    bd.desconectar();
    cout << "\nPrueba finalizada." << endl;
    return 0;
}