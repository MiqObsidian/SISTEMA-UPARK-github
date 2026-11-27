#ifndef ADMIN_H
#define ADMIN_H

#include <string>
#include "CuentaPerfil.h"

using std::string;

class Admin : public CuentaPerfil {
private:
    string id_admin;
    string nivel_acceso;

public:
    // Constructor
    Admin(const string& id_cuenta, const string& estado, const string& fecha_creacion, const string& correo, const string& contrasena, const string& telefono, const string& nombre, const string& apellido, const string& id_admin, const string& nivel_acceso);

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
    string getIdAdmin() const;
    string getNivelAcceso() const;


    // Setter
    void setNivelAcceso(const string& nivel_acceso);

};

#endif  