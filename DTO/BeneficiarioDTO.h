#ifndef BENEFICIARIO_DTO_H
#define BENEFICIARIO_DTO_H

#include <string>

using std::string;

struct BeneficiarioDTO {
    string idBeneficiario;
    string estado;
    string fechaCreacion;
    string correo;
    string telefono;
    string nombre;
    string apellido;

    string periodoAutorizacion;
    string periodoInicio;   // "AAAA-MM-DD"
    string periodoFin;      // "AAAA-MM-DD"
    string cajonAsignado;
    string areaEstacionamiento;

    string tipoBeneficiario;
    string identificadorInstitucional;
};

#endif