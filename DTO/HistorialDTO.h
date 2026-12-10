#ifndef HISTORIAL_DTO_H
#define HISTORIAL_DTO_H

#include <string>

struct HistorialDTO {
    std::string nombreBeneficiario;
    std::string identificadorInstitucional;
    std::string placa;
    std::string horaEntrada;
    std::string horaSalida;
    std::string fecha;
};

#endif
