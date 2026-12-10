#include <iostream>
#include "../Database/ConexionBD.h"
#include "../Repository/BeneficiarioRepository.h"
#include "../Repository/VehiculoRepository.h"
#include "../Repository/RegistroRepository.h"
#include "../Service/BeneficiarioService.h"
#include "../Service/VehiculoService.h"
#include "../Service/AccesoService.h"

using namespace std;

void mostrar(const string& titulo, const ResultadoDTO& r) {
    cout << titulo << ": " << (r.exito ? "OK" : "FALLO") << " - " << r.mensaje << endl;
}

BeneficiarioDTO crearPedro() {
    BeneficiarioDTO b;
    b.nombre = "Pedro";
    b.apellido = "Ramirez";
    b.correo = "pedro@ipn.mx";
    b.telefono = "5566666666";
    b.periodoAutorizacion = "2026-2027";
    b.periodoInicio = "2026-08-01";
    b.periodoFin = "2027-07-31";
    b.cajonAsignado = "3";
    b.areaEstacionamiento = "Zona A";
    b.tipoBeneficiario = "Estudiante";
    b.identificadorInstitucional = "2025999001";
    return b;
}

VehiculoDTO crearVehiculo(const string& placa) {
    VehiculoDTO v;
    v.placa = placa;
    v.marca = "Toyota";
    v.modelo = "Yaris";
    v.color = "Azul";
    v.tipo = "Sedan";
    return v;
}

int main() {
    ConexionBD bd;

    if (!bd.conectar()) {
        cout << "Error de conexion:" << endl << bd.getUltimoError() << endl;
        return 1;
    }

    BeneficiarioRepository repoBeneficiarios(bd);
    VehiculoRepository repoVehiculos(bd);
    RegistroRepository repoRegistros(bd);

    BeneficiarioService beneficiarios(repoBeneficiarios, repoRegistros);
    VehiculoService vehiculos(repoBeneficiarios, repoVehiculos);
    AccesoService acceso(repoBeneficiarios, repoVehiculos, repoRegistros);

    const string pedro = "2025999001";

    cout << "--- Beneficiarios ---" << endl;
    mostrar("1. Registrar", beneficiarios.registrar(crearPedro()));
    mostrar("2. Identificador repetido", beneficiarios.registrar(crearPedro()));

    BeneficiarioDTO otro = crearPedro();
    otro.identificadorInstitucional = "2025999002";
    mostrar("3. Cajon ya asignado", beneficiarios.registrar(otro));

    otro.cajonAsignado = "99";
    mostrar("4. Cajon inexistente", beneficiarios.registrar(otro));

    otro = crearPedro();
    otro.identificadorInstitucional = "2025999003";
    otro.nombre = "";
    mostrar("5. Nombre vacio", beneficiarios.registrar(otro));

    otro = crearPedro();
    otro.periodoInicio = "2027-08-01";
    mostrar("6. Fechas invertidas", beneficiarios.registrar(otro));

    otro = crearPedro();
    otro.telefono = "55abc";
    mostrar("7. Telefono con letras", beneficiarios.registrar(otro));

    otro = crearPedro();
    otro.tipoBeneficiario = "Visitante";
    mostrar("8. Tipo invalido", beneficiarios.registrar(otro));

    BeneficiarioDTO consultado;
    mostrar("9. Consultar", beneficiarios.consultar(pedro, consultado));
    cout << "   " << consultado.nombre << " " << consultado.apellido
         << " | " << consultado.estado << " | " << consultado.periodoAutorizacion << endl;

    consultado.telefono = "5577777777";
    mostrar("10. Actualizar", beneficiarios.actualizar(consultado));
    beneficiarios.consultar(pedro, consultado);
    cout << "   Telefono ahora: " << consultado.telefono << endl;

    mostrar("11. Renovar periodo", beneficiarios.renovarPeriodo(pedro, "2026-2027B", "2026-09-01", "2027-08-31"));
    mostrar("12. Renovar con fechas invertidas", beneficiarios.renovarPeriodo(pedro, "2026-2027B", "2027-09-01", "2026-08-31"));

    cout << "\n--- Vehiculos ---" << endl;
    mostrar("13. Registrar (placa con espacios y minusculas)", vehiculos.registrar(pedro, crearVehiculo(" xyz9876 ")));
    mostrar("14. Placa repetida", vehiculos.registrar(pedro, crearVehiculo("XYZ9876")));
    mostrar("15. Placa invalida", vehiculos.registrar(pedro, crearVehiculo("A!")));

    VehiculoDTO sinMarca = crearVehiculo("XYZ9880");
    sinMarca.marca = "";
    mostrar("16. Marca vacia", vehiculos.registrar(pedro, sinMarca));

    mostrar("17. Segundo vehiculo", vehiculos.registrar(pedro, crearVehiculo("XYZ9877")));
    mostrar("18. Tercer vehiculo", vehiculos.registrar(pedro, crearVehiculo("XYZ9878")));
    mostrar("19. Cuarto vehiculo (limite)", vehiculos.registrar(pedro, crearVehiculo("XYZ9879")));

    vector<VehiculoDTO> lista;
    mostrar("20. Consultar vehiculos", vehiculos.consultar(pedro, lista));
    for (const VehiculoDTO& v : lista) {
        cout << "   " << v.placa << " | " << v.marca << " " << v.modelo << endl;
    }

    cout << "\n--- Baja y reactivacion ---" << endl;
    mostrar("21. Dar de baja", beneficiarios.darDeBaja(pedro));
    mostrar("22. Dar de baja repetido", beneficiarios.darDeBaja(pedro));
    mostrar("23. Vehiculo a un beneficiario inactivo", vehiculos.registrar(pedro, crearVehiculo("XYZ9881")));

    // Carlos con un vehiculo dentro no puede darse de baja
    mostrar("24. Entrada de Carlos", acceso.registrarEntrada("2025630123", "ABC1234", 2));
    mostrar("25. Baja con vehiculo dentro", beneficiarios.darDeBaja("2025630123"));
    acceso.solicitarSalida("2025630123");
    acceso.confirmarSalida("2025630123");

    mostrar("26. Reactivar", beneficiarios.reactivar(pedro));
    mostrar("27. Reactivar repetido", beneficiarios.reactivar(pedro));

    vector<BeneficiarioDTO> todos;
    mostrar("28. Listar", beneficiarios.listar(todos));

    bd.desconectar();
    return 0;
}