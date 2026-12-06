#ifndef PASSWORD_HASHER_H
#define PASSWORD_HASHER_H

#include <string>

using std::string;

class PasswordHasher {
public:
    // Devuelve "pbkdf2$iteraciones$sal$hash" (hex). Cadena vacia si falla.
    static string hashear(const string& contrasena);

    // Compara una contrasena con el hash almacenado
    static bool verificar(const string& contrasena, const string& almacenado);
};

#endif