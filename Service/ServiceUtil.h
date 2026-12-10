#ifndef SERVICE_UTIL_H
#define SERVICE_UTIL_H

#include <string>

#include "../DTO/ResultadoDTO.h"

// Funciones de apoyo compartidas por los Services
namespace util {

    // Crea un ResultadoDTO
    inline ResultadoDTO resultado(bool exito, const std::string& mensaje, const std::string& dato = "") {
        ResultadoDTO r;
        r.exito = exito;
        r.mensaje = mensaje;
        r.dato = dato;
        return r;
    }

    // Quita el prefijo "[SQLSTATE] [Microsoft][ODBC...]" y deja el mensaje final
    inline std::string limpiarError(const std::string& error) {
        size_t pos = error.rfind(']');
        std::string texto = (pos == std::string::npos) ? error : error.substr(pos + 1);

        size_t inicio = texto.find_first_not_of(" \n\r\t");
        size_t fin = texto.find_last_not_of(" \n\r\t");
        if (inicio == std::string::npos) {
            return error;
        }
        return texto.substr(inicio, fin - inicio + 1);
    }

    // true si "texto" contiene "fragmento"
    inline bool contiene(const std::string& texto, const std::string& fragmento) {
        return texto.find(fragmento) != std::string::npos;
    }

    // Quita espacios al inicio y al final
    inline std::string recortar(const std::string& texto) {
        size_t inicio = texto.find_first_not_of(" \t\r\n");
        if (inicio == std::string::npos) {
            return "";
        }
        size_t fin = texto.find_last_not_of(" \t\r\n");
        return texto.substr(inicio, fin - inicio + 1);
    }
}

#endif