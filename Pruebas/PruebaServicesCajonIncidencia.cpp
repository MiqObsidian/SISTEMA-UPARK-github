#include <iostream>
#include "../Database/ConexionBD.h"
#include "../Repository/CajonRepository.h"
#include "../Repository/IncidenciaRepository.h"
#include "../Repository/BeneficiarioRepository.h"
#include "../Repository/VehiculoRepository.h"
#include "../Repository/RegistroRepository.h"
#include "../Service/CajonService.h"
#include "../Service/IncidenciaService.h"
#include "../Service/VehiculoService.h"
#include "../Service/AccesoService.h"

using namespace std;

void mostrar(const string& titulo, const ResultadoDTO& r) {
    cout << titulo << ": " << (r.exito ? "OK" : "FALLO") << " - " << r.mensaje << endl;
}

int main() {
    ConexionBD bd;

    if (!bd.conectar()) {
        cout << "Error de conexion:" << endl << bd.getUltimoError() << endl;
        return 1;
    }

    CajonRepository repoCajones(bd);
    IncidenciaRepository repoIncidencias(bd);
    BeneficiarioRepository repoBeneficiarios(bd);
    VehiculoRepository repoVehiculos(bd);
    RegistroRepository repoRegistros(bd);

    CajonService cajones(repoCajones);
    IncidenciaService incidencias(repoIncidencias);
    VehiculoService vehiculos(repoBeneficiarios, repoVehiculos);
    AccesoService acceso(repoBeneficiarios, repoVehiculos, repoRegistros);

    const string carlos = "2025630123";
    const string maria = "EMP-9876";

    // Vehiculo ABC1234 de Carlos
    vector<VehiculoDTO> lista;
    vehiculos.consultar(carlos, lista);
    VehiculoDTO vehiculoCarlos;
    bool encontrado = false;
    for (const VehiculoDTO& v : lista) {
        if (v.placa == "ABC1234") {
            vehiculoCarlos = v;
            encontrado = true;
        }
    }
    if (!encontrado) {
        cout << "No se encontro el vehiculo ABC1234 de Carlos." << endl;
        return 1;
    }

    cout << "--- Cajones ---" << endl;
    CajonDTO c;
    mostrar("1. Consultar cajon 1", cajones.consultar(1, "Zona A", c));
    cout << "   Cajon " << c.numCajon << " | " << c.estado << " | " << c.zona << endl;
    mostrar("2. Consultar cajon inexistente", cajones.consultar(99, "Zona A", c));
    mostrar("3. Deshabilitar cajon 2", cajones.cambiarEstado(2, "Zona A", "Deshabilitado"));
    mostrar("4. Deshabilitar repetido", cajones.cambiarEstado(2, "Zona A", "Deshabilitado"));
    mostrar("5. Poner Ocupado a mano", cajones.cambiarEstado(2, "Zona A", "Ocupado"));
    mostrar("6. Estado invalido", cajones.cambiarEstado(2, "Zona A", "Roto"));
    mostrar("7. Habilitar cajon 2", cajones.cambiarEstado(2, "Zona A", "Libre"));

    ResultadoDTO entrada = acceso.registrarEntrada(carlos, "ABC1234", 2);
    mostrar("8. Entrada de Carlos", entrada);
    if (!entrada.exito) {
        return 1;
    }
    const string idRegistro = entrada.dato;

    mostrar("9. Liberar con vehiculo dentro", cajones.cambiarEstado(1, "Zona A", "Libre"));
    mostrar("10. Deshabilitar con vehiculo dentro", cajones.cambiarEstado(1, "Zona A", "Deshabilitado"));
    mostrar("11. Liberar deshabilitado con vehiculo dentro", cajones.cambiarEstado(1, "Zona A", "Libre"));

    cout << "\n--- Vehiculos ---" << endl;
    vehiculoCarlos.color = "Negro";
    mostrar("12. Modificar vehiculo que esta dentro", vehiculos.actualizar(carlos, vehiculoCarlos));

    // Salida de Carlos: el cajon 1 debe quedar Deshabilitado
    acceso.solicitarSalida(carlos);
    acceso.confirmarSalida(carlos);

    mostrar("13. Consultar cajon 1 tras la salida", cajones.consultar(1, "Zona A", c));
    cout << "   Estado: " << c.estado << endl;
    mostrar("14. Habilitar cajon 1", cajones.cambiarEstado(1, "Zona A", "Libre"));

    mostrar("15. Cambiar color", vehiculos.actualizar(carlos, vehiculoCarlos));
    vehiculoCarlos.color = "Rojo";
    vehiculos.actualizar(carlos, vehiculoCarlos);   // restaurar el color original

    mostrar("16. Vehiculo de otro beneficiario", vehiculos.actualizar(maria, vehiculoCarlos));

    VehiculoDTO mala = vehiculoCarlos;
    mala.placa = "A!";
    mostrar("17. Placa invalida", vehiculos.actualizar(carlos, mala));

    VehiculoDTO temporal;
    temporal.placa = "TMP0001";
    temporal.marca = "Nissan";
    temporal.modelo = "March";
    temporal.color = "Gris";
    temporal.tipo = "Hatchback";
    mostrar("18. Registrar vehiculo temporal", vehiculos.registrar(carlos, temporal));

    vehiculos.consultar(carlos, lista);
    for (VehiculoDTO v : lista) {
        if (v.placa == "TMP0001") {
            v.placa = "ABC1234";
            mostrar("19. Placa duplicada", vehiculos.actualizar(carlos, v));
        }
    }

    cout << "\n--- Incidencias ---" << endl;
    IncidenciaDTO inc;
    inc.tipoIncidencia = "Vehiculo no registrado";
    inc.descripcion = "Intento de ingreso con placas distintas.";
    inc.idRegistro = idRegistro;
    inc.idOperador = "2";

    ResultadoDTO r = incidencias.registrar(inc);
    mostrar("20. Registrar", r);
    int idInc = r.exito ? stoi(r.dato) : 0;

    IncidenciaDTO malaInc = inc;
    malaInc.tipoIncidencia = "";
    mostrar("21. Tipo vacio", incidencias.registrar(malaInc));

    malaInc = inc;
    malaInc.descripcion = string(201, 'x');
    mostrar("22. Descripcion muy larga", incidencias.registrar(malaInc));

    malaInc = inc;
    malaInc.idRegistro = "9999";
    mostrar("23. Registro inexistente", incidencias.registrar(malaInc));

    malaInc = inc;
    malaInc.idOperador = "9999";
    mostrar("24. Operador inexistente", incidencias.registrar(malaInc));

    malaInc = inc;
    malaInc.idRegistro = "abc";
    mostrar("25. Ids no numericos", incidencias.registrar(malaInc));

    IncidenciaDTO consultada;
    mostrar("26. Consultar", incidencias.consultar(idInc, consultada));
    cout << "   " << consultada.tipoIncidencia << " | " << consultada.estado << endl;

    mostrar("27. Resolver", incidencias.resolver(idInc));
    mostrar("28. Resolver repetido", incidencias.resolver(idInc));
    mostrar("29. Reabrir", incidencias.reabrir(idInc));
    mostrar("30. Reabrir repetido", incidencias.reabrir(idInc));

    vector<IncidenciaDTO> abiertas;
    mostrar("31. Listar abiertas", incidencias.listarPorEstado("Abierta", abiertas));
    mostrar("32. Listar con estado invalido", incidencias.listarPorEstado("Cerrada", abiertas));
    mostrar("33. Consultar inexistente", incidencias.consultar(9999, consultada));

    cout << "\n--- Resumen de cajones ---" << endl;
    int libres = 0, ocupados = 0, deshabilitados = 0;
    mostrar("34. Resumen", cajones.resumen(libres, ocupados, deshabilitados));
    cout << "   Libres " << libres << " | Ocupados " << ocupados
         << " | Deshabilitados " << deshabilitados << endl;

    bd.desconectar();
    return 0;
}