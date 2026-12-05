#include "Usuario.h"
// #include <sstream>
#include <ctime>

using namespace std;



// Constructor con parámetros
Usuario::Usuario(const string& id_cuenta, const string& estado, const string& fecha_creacion, const string& correo, const string& contrasena, const string& telefono, const string& nombre, const string& apellido, const string& periodoAutorizacion, const string& cajonAsignado, const string& areaEstacionamiento)
        : CuentaPerfil(id_cuenta, estado, fecha_creacion, correo, contrasena, telefono, nombre, apellido) {
    this->periodoAutorizacion = periodoAutorizacion;
    this->cajonAsignado = cajonAsignado;
    this->areaEstacionamiento = areaEstacionamiento;
    horaEntrada = 0;
    horaSalida = 0;
    tiempoPermanencia = 0;
}

// Getters
string Usuario::getPeriodoAutorizacion() const {
    return periodoAutorizacion;
}

vector<Vehiculo> Usuario::getVehiculos() const {
    return vehiculos;
}

string Usuario::getCajonAsignado() const {
    return cajonAsignado;
}

string Usuario::getAreaEstacionamiento() const {
    return areaEstacionamiento;
}

time_t Usuario::getHoraEntrada() const {
    return horaEntrada;
}

time_t Usuario::getHoraSalida() const {
    return horaSalida;
}

double  Usuario::getTiempoPermanencia() const {
    return tiempoPermanencia;
}

// SQL Server
int Usuario::getIdBeneficiario() const {
    return idBeneficiario;
}


// Setters
void Usuario::setPeriodoAutorizacion(const string& periodoAutorizacion) {
    this->periodoAutorizacion = periodoAutorizacion;
}

void Usuario::setCajonAsignado(const string& cajonAsignado) {
    this->cajonAsignado = cajonAsignado;
}

// SQL Server
void Usuario::setIdBeneficiario(int id) {
    idBeneficiario = id;
}

// Asociar vehículo
bool Usuario::asociarVehiculo(const Vehiculo& vehiculo) {
    if (vehiculos.size() >= 3) {
        return false;
    }

    vehiculos.push_back(vehiculo); // push_back: Añade un nuevo elemento al final del contenedor y aumenta su tamaño en uno
    return true;                   // Es un método propio de <vector>
}

// Asociar cajón
void Usuario::asociarAreaEstacionamiento(const string& cajon) {
    cajonAsignado = cajon;
}

// Registrar entrada
void Usuario::registroEntrada(time_t hora) {
    horaEntrada = hora;
}

// Registrar salida
void Usuario::registroSalida(time_t hora) {
    horaSalida = hora;
}

// Calcular tiempo de estancia
void Usuario::calcularTiempoEstancia() {
    if (horaEntrada == 0 || horaSalida == 0 || horaSalida < horaEntrada) {
        tiempoPermanencia = 0;
        return; // sirve para terminar de inmediato la ejecución de una función que no devuelve nada, 
    }           // es decir, una función declarada como void

    tiempoPermanencia = difftime(horaSalida, horaEntrada) / 60; //
    /*
    "difftime()"" resta dos valores: horaSalida - horaEntrada
    Y devuelve la diferencia en SEGUNDOS como double. Al dividirla entre 60 se convierte a
    minutos, y el resultado se guarda en tiempoPermanencia.
    */

}