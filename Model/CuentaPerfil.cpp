
#include "CuentaPerfil.h"

using namespace std;
using std::string;

// Constructor 
CuentaPerfil::CuentaPerfil (int _id_cuenta, string _estado, string _fecha_creacion, string _correo, string _contrasenaHash, string _telefono, string _nombre, string _apellido)
            : id_cuenta(_id_cuenta), estado(_estado), fecha_creacion(_fecha_creacion), correo(_correo), contrasenaHash(_contrasenaHash), telefono(_telefono), nombre(_nombre), apellido(_apellido){}
