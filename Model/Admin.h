#ifndef ADMIN_H
#define ADMIN_H

#include <string>
#include "CuentaPerfil.h"

using std::string;

class Admin : public CuentaPerfil {
private:
    int id_admin;
    string nivel_acceso;

public:
    // Constructor
    Admin(int id_cuenta, const string& estado, const string& fecha_creacion, const string& correo, const string& contrasenaHash, const string& telefono, const string& nombre, const string& apellido, int id_admin, const string& nivel_acceso);

    // Métodos 
    void registrarBeneficiarios();
    void actualizarInformacion();
    void administrarCajones();
    void consultarReportes();
    void bajaBeneficiario();
    void asignarCajon();
    void asignarAreaEstacionamiento();
    void consultarEntrada();
    void consultarSalida();

    // Getters
    int getIdAdmin() const;
    string getNivelAcceso() const;


    // Setter
    void setNivelAcceso(const string& nivel_acceso);

};

#endif  