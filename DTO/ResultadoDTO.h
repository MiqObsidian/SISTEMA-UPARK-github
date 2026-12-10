#ifndef RESULTADO_DTO_H
#define RESULTADO_DTO_H

#include <string>

using std::string;

struct ResultadoDTO {
    bool exito = false;
    string mensaje;   // Texto listo para mostrar en la View
    string dato;      // Dato opcional (por ejemplo, el id del registro creado)
};

#endif