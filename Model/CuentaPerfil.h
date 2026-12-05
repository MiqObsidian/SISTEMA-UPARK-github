#ifndef CUENTA_PERFIL_H
#define CUENTA_PERFIL_H

#include <string>

using std::string; //Esto para no poner "std::" cada que declaramos una variable de tipo string

class CuentaPerfil {

    protected:
    int id_cuenta;
    string estado;
    string fecha_creacion;
    string correo;
    string contrasenaHash;
    string telefono;
    string nombre;
    string apellido;

    public:
    //CONTRUCTOR
    CuentaPerfil(int _id_cuenta, string _estado, string _fecha_creacion, string _correo, string _contrasenaHash, string _telefono, string _nombre, string _apellido);

    virtual ~CuentaPerfil()= default;

    //METODOS DE LA CLASE
    void iniciarSesion();
    void cerrarSesion();
    void verificarPermisos();
    void actualizarEstado();
    void cambiarContrasena();

};

#endif