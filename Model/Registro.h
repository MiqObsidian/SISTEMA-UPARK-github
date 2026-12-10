#ifndef REGISTRO_H
#define REGISTRO_H

#include <ctime>

class Registro {
private:
    int idRegistro;
    int idVehiculo;
    int idOperador;
    time_t fechaHoraEntrada;
    time_t fechaHoraSalida;
    bool solicitudSalida;

    // CLASE AMIGA: el Operador puede acceder a los atributos privados del Registro
    friend class Operador;

public:
    Registro(int idRegistro, int idVehiculo, int idOperador, time_t fechaHoraEntrada, time_t fechaHoraSalida, bool solicitudSalida);

    int getIdRegistro() const;
    int getIdVehiculo() const;
    int getIdOperador() const;
    time_t getFechaHoraEntrada() const;
    time_t getFechaHoraSalida() const;
    bool getSolicitudSalida() const;

    void setFechaHoraSalida(time_t fechaHoraSalida);
    void setSolicitudSalida(bool solicitudSalida);
    double calcularTiempo() const;
};

#endif

