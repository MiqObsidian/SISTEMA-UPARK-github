#include <iostream>
#include "../Controller/Aplicacion.h"

using namespace std;

void mostrar(const string& titulo, const ResultadoDTO& r) {
    cout << titulo << ": " << (r.exito ? "OK" : "FALLO") << " - " << r.mensaje << endl;
}

int main() {
    Aplicacion app;

    if (!app.iniciar()) {
        cout << "Error de conexion:" << endl << app.getUltimoError() << endl;
        return 1;
    }

    const string carlos = "2025630123";
    BeneficiarioDTO b;
    vector<BeneficiarioDTO> todos;

    mostrar("1. Login admin", app.auth().iniciarSesion("admin1", "Admin1234"));

    mostrar("2. Consultar a Carlos", app.beneficiarios().consultar(carlos, b));
    cout << "   " << b.periodoAutorizacion << " | " << b.periodoInicio << " -> " << b.periodoFin << endl;

    mostrar("3. Listar beneficiarios", app.beneficiarios().listar(todos));
    for (const BeneficiarioDTO& x : todos) {
        cout << "   " << x.nombre << " | " << x.periodoAutorizacion
             << " | " << x.periodoInicio << " -> " << x.periodoFin << endl;
    }

    mostrar("4. Renovar periodo de Carlos", app.beneficiarios().renovarPeriodo(carlos, "2026-2027B", "2026-09-01", "2027-08-31"));
    app.beneficiarios().consultar(carlos, b);
    cout << "   " << b.periodoAutorizacion << " | " << b.periodoInicio << " -> " << b.periodoFin << endl;

    // Restaurar el periodo original
    mostrar("5. Restaurar periodo", app.beneficiarios().renovarPeriodo(carlos, "2026-2027", "2026-08-01", "2027-07-31"));
    app.beneficiarios().consultar(carlos, b);
    cout << "   " << b.periodoAutorizacion << " | " << b.periodoInicio << " -> " << b.periodoFin << endl;

    app.auth().cerrarSesion();
    return 0;
}