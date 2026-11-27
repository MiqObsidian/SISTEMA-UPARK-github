
#include "CuentaPerfil.h"
#include <iostream>

using namespace std;
using std::string;

// Constructor 
CuentaPerfil::CuentaPerfil::CuentaPerfil (string _id_cuenta, string _estado, string _fecha_creacion, string _correo, string _contrasena, string _telefono, string _nombre, string _apellido)
            : id_cuenta(_id_cuenta), estado(_estado), fecha_creacion(_fecha_creacion), correo(_correo), contrasena(_contrasena), telefono(_telefono), nombre(_nombre), apellido(_apellido){}


// Iniciar sesión
void CuentaPerfil::iniciarSesion() {
    cout << "Iniciando sesion..." << endl;
}

// Cerrar sesión
void CuentaPerfil::cerrarSesion() {
    cout << "Sesion cerrada." << endl;
}

// Verificar permisos
void CuentaPerfil::verificarPermisos() {
    cout << "Verificando permisos de la cuenta..." << endl;
}

// Actualizar estado
void CuentaPerfil::actualizarEstado() {
    cout << "Actualizando estado de la cuenta..." << endl;
}

// Cambiar contraseña
void CuentaPerfil::cambiarContrasena() {
    cout << "Cambio de contrasena solicitado." << endl;
}

// Función friend
void mostrarPerfil(const CuentaPerfil& cuenta) {
   /* cout << "===== PERFIL DE CUENTA =====" << endl;
    cout << "ID: " << cuenta.idCuenta << endl;
    cout << "Nombre: " << cuenta.nombre << " "
         << cuenta.apellido << endl;
    cout << "Correo: " << cuenta.correo << endl;
    cout << "Telefono: " << cuenta.telefono << endl;
    cout << "Estado: " << cuenta.estado << endl;
    */
}
