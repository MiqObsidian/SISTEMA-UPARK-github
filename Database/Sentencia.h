#ifndef SENTENCIA_H
#define SENTENCIA_H

#include "ConexionBD.h"

#include <string>
#include <vector>

using std::string;
using std::vector;

class Sentencia {
private:
    ConexionBD& conexion;
    SQLHSTMT sentencia;
    vector<string> valoresTexto;
    vector<int> valoresEntero;
    vector<SQLLEN> indicadores;
    bool preparada;
    bool parametrosValidos;
    string ultimoError;

    void guardarError(SQLSMALLINT tipoHandle, SQLHANDLE handle);
    bool validarPosicion(int pos);

public:
    explicit Sentencia(ConexionBD& conexion);
    ~Sentencia();

    Sentencia(const Sentencia&) = delete;
    Sentencia& operator=(const Sentencia&) = delete;

    bool preparar(const string& sql);
    void bindTexto(int pos, const string& valor);
    void bindEntero(int pos, int valor);
    bool ejecutar();
    bool siguiente();
    string leerTexto(int col);
    int leerEntero(int col);
    string getUltimoError() const;
};

#endif
