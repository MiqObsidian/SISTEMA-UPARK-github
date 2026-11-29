#include <iostream>
#include "../Database/ConexionBD.h"

using namespace std;

int main() {
    ConexionBD bd;

    if (bd.conectar()) {
        cout << "Conexion exitosa a Proyecto_UPark." << endl;
    } else {
        cout << "Fallo la conexion:" << endl;
        cout << bd.getUltimoError() << endl;
        return 1;
    }

    bd.desconectar();
    cout << "Desconectado. Estado: " << bd.estaConectado() << endl;
    return 0;
}