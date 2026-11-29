
#include <iostream>
#include "../Database/ConexionBD.h"

using namespace std;

int main() {

    ConexionBD bd;

    // 1. Establecer conexion
    if (!bd.conectar()) {
        cout << "Error de conexion: " << endl;
        cout << bd.getUltimoError() << endl;
        return 1;
    }

    cout << "Conexion exitosa." << endl;

    // 2. Crear un manejador para ejecutar consultas
    SQLHSTMT consulta;

    SQLRETURN resultado = SQLAllocHandle(SQL_HANDLE_STMT, bd.getHandle(), &consulta
    );

    if (!SQL_SUCCEEDED(resultado)) {
        cout << "Error al crear la consulta." << endl;
        bd.desconectar();
        return 1;
    }

    // 3. Preparar y ejecutar la consulta
    SQLCHAR sentencia[] =
        "SELECT TOP 5 Id_Beneficiario, Nombre, Apellido "
        "FROM Beneficiario";

    resultado = SQLExecDirectA(consulta, sentencia, SQL_NTS
    );

    if (!SQL_SUCCEEDED(resultado)) {
        cout << "Error al ejecutar la consulta." << endl;
        SQLFreeHandle(SQL_HANDLE_STMT, consulta);
        bd.desconectar();
        return 1;
    }

    // 4. Obtener y mostrar los resultados
    cout << "\n--- BENEFICIARIOS REGISTRADOS ---\n";

    while (SQL_SUCCEEDED(SQLFetch(consulta))) {

        SQLINTEGER id;
        SQLCHAR nombre[50];
        SQLCHAR apellido[50];

        SQLGetData(consulta, 1, SQL_C_SLONG, &id, sizeof(id), nullptr);

        SQLGetData(consulta, 2, SQL_C_CHAR, nombre, sizeof(nombre), nullptr);

        SQLGetData(consulta, 3, SQL_C_CHAR, apellido, sizeof(apellido), nullptr);

        cout << "ID: " << id << endl;
        cout << "Nombre: " << nombre << endl;
        cout << "Apellido: " << apellido << endl;
        cout << "--------------------------" << endl;
    }

    // 5. Liberar recursos
    SQLFreeHandle(SQL_HANDLE_STMT, consulta);

    bd.desconectar();

    cout << "\nConsulta finalizada." << endl;

    return 0;
}
