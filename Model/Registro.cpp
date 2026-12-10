#include "Registro.h"

#include <ctime>

Registro::Registro(int idRegistro, int idVehiculo, int idOperador, time_t fechaHoraEntrada, time_t fechaHoraSalida, bool solicitudSalida)
    : idRegistro(idRegistro), idVehiculo(idVehiculo), idOperador(idOperador), fechaHoraEntrada(fechaHoraEntrada), fechaHoraSalida(fechaHoraSalida), solicitudSalida(solicitudSalida) {}

int Registro::getIdRegistro() const {
    return idRegistro;
}

int Registro::getIdVehiculo() const {
    return idVehiculo;
}

int Registro::getIdOperador() const {
    return idOperador;
}

time_t Registro::getFechaHoraEntrada() const {
    return fechaHoraEntrada;
}

time_t Registro::getFechaHoraSalida() const {
    return fechaHoraSalida;
}

bool Registro::getSolicitudSalida() const {
    return solicitudSalida;
}

void Registro::setFechaHoraSalida(time_t fechaHoraSalida) {
    this->fechaHoraSalida = fechaHoraSalida;
}

void Registro::setSolicitudSalida(bool solicitudSalida) {
    this->solicitudSalida = solicitudSalida;
}

double Registro::calcularTiempo() const {
    if (fechaHoraEntrada == 0 || fechaHoraSalida == 0 || fechaHoraSalida < fechaHoraEntrada) {
        return 0;
    }

    return std::difftime(fechaHoraSalida, fechaHoraEntrada) / 60;
}
