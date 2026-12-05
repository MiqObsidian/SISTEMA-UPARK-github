#include "Asignacion.h"

Asignacion::Asignacion(int idAsignacion, int idBeneficiario, int idCajon, const string& periodo)
    : idAsignacion(idAsignacion), idBeneficiario(idBeneficiario), idCajon(idCajon), periodo(periodo) {}

int Asignacion::getIdAsignacion() const {
    return idAsignacion;
}

int Asignacion::getIdBeneficiario() const {
    return idBeneficiario;
}

int Asignacion::getIdCajon() const {
    return idCajon;
}

string Asignacion::getPeriodo() const {
    return periodo;
}
