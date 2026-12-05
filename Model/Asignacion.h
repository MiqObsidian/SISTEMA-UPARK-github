#ifndef ASIGNACION_H
#define ASIGNACION_H

#include <string>

using std::string;

class Asignacion {
private:
    int idAsignacion;
    int idBeneficiario;
    int idCajon;
    string periodo;

public:
    Asignacion(int idAsignacion, int idBeneficiario, int idCajon, const string& periodo);

    int getIdAsignacion() const;
    int getIdBeneficiario() const;
    int getIdCajon() const;
    string getPeriodo() const;
};

#endif
