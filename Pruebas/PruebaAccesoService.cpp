#include <iostream>
#include "../Database/ConexionBD.h"
#include "../Repository/BeneficiarioRepository.h"
#include "../Repository/VehiculoRepository.h"
#include "../Repository/RegistroRepository.h"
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

    BeneficiarioRepository beneficiarios(bd);
    VehiculoRepository vehiculos(bd);
    RegistroRepository registros(bd);
    AccesoService servicio(beneficiarios, vehiculos, registros);

    const string boleta = "2025630123";

    mostrar("1. Entrada (placa en minusculas)", servicio.registrarEntrada(boleta, "abc1234", 2));
    mostrar("2. Entrada repetida", servicio.registrarEntrada(boleta, "ABC1234", 2));
    mostrar("3. Confirmar salida sin solicitud", servicio.confirmarSalida(boleta));
    mostrar("4. Solicitar salida", servicio.solicitarSalida(boleta));
    mostrar("5. Solicitar salida repetida", servicio.solicitarSalida(boleta));
    mostrar("6. Confirmar salida", servicio.confirmarSalida(boleta));
    mostrar("7. Confirmar salida repetida", servicio.confirmarSalida(boleta));
    mostrar("8. Solicitar salida sin vehiculo dentro", servicio.solicitarSalida(boleta));
    mostrar("9. Placa ajena", servicio.registrarEntrada(boleta, "ZZZ9999", 2));
    mostrar("10. Identificador inexistente", servicio.registrarEntrada("0000000000", "ABC1234", 2));
    mostrar("11. Datos vacios", servicio.registrarEntrada("", "", 2));

    bd.desconectar();
    return 0;
}