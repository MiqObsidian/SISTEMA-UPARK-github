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

    ResumenDTO resumen;
    vector<MovimientoDTO> lista;

    mostrar("1. Resumen sin sesion", app.dashboard().resumen(resumen));
    mostrar("2. Login operador", app.auth().iniciarSesion("jramirez", "Ope12345"));

    mostrar("3. Resumen", app.dashboard().resumen(resumen));
    cout << "   Dentro " << resumen.vehiculosDentro
         << " | Entradas hoy " << resumen.entradasHoy
         << " | Salidas hoy " << resumen.salidasHoy
         << " | Libres " << resumen.cajonesLibres
         << " | Ocupados " << resumen.cajonesOcupados
         << " | Solicitudes " << resumen.solicitudesPendientes
         << " | Incidencias " << resumen.incidenciasActivas << endl;

    mostrar("4. Ultimos movimientos", app.dashboard().ultimosMovimientos(10, lista));
    for (const MovimientoDTO& m : lista) {
        cout << "   " << m.idRegistro << " | " << m.placa << " | " << m.nombreBeneficiario
             << " | " << m.tipoMovimiento << " | " << m.fechaHora << " | Cajon " << m.numCajon << endl;
    }

    app.auth().cerrarSesion();
    return 0;
}