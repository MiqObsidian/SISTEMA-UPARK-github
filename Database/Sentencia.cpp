#include "Sentencia.h"

#include <cstring>

Sentencia::Sentencia(ConexionBD& conexion)
    : conexion(conexion), sentencia(SQL_NULL_HSTMT), preparada(false), parametrosValidos(false) {
    if (!conexion.estaConectado()) {
        ultimoError = "No existe una conexión activa con la base de datos.";
        return;
    }

    SQLRETURN resultado = SQLAllocHandle(
        SQL_HANDLE_STMT,
        conexion.getHandle(),
        &sentencia
    );

    if (!SQL_SUCCEEDED(resultado)) {
        guardarError(SQL_HANDLE_DBC, conexion.getHandle());
        if (ultimoError.empty()) {
            ultimoError = "No se pudo crear la sentencia SQL.";
        }
    }
}

Sentencia::~Sentencia() {
    if (sentencia != SQL_NULL_HSTMT) {
        SQLFreeHandle(SQL_HANDLE_STMT, sentencia);
    }
}

void Sentencia::guardarError(SQLSMALLINT tipoHandle, SQLHANDLE handle) {
    ultimoError.clear();

    if (handle == SQL_NULL_HANDLE) {
        ultimoError = "No hay un identificador ODBC válido para recuperar el error.";
        return;
    }

    SQLCHAR estado[SQL_SQLSTATE_SIZE + 1] = { 0 };
    SQLCHAR mensaje[SQL_MAX_MESSAGE_LENGTH] = { 0 };
    SQLINTEGER codigoError = 0;
    SQLSMALLINT longitud = 0;

    for (SQLSMALLINT registro = 1; ; ++registro) {
        SQLRETURN resultado = SQLGetDiagRec(
            tipoHandle,
            handle,
            registro,
            estado,
            &codigoError,
            mensaje,
            sizeof(mensaje),
            &longitud
        );

        if (resultado == SQL_NO_DATA) {
            break;
        }

        if (!SQL_SUCCEEDED(resultado)) {
            break;
        }

        ultimoError += "[" + string(reinterpret_cast<char*>(estado)) + "] "
            + string(reinterpret_cast<char*>(mensaje)) + "\n";
    }

    if (ultimoError.empty()) {
        ultimoError = "ODBC no devolvió detalles del error.";
    }
}

bool Sentencia::validarPosicion(int pos) {
    if (!preparada || pos < 1 || static_cast<size_t>(pos) > valoresTexto.size()) {
        ultimoError = "La posición del parámetro no es válida.";
        parametrosValidos = false;
        return false;
    }

    return true;
}

bool Sentencia::preparar(const string& sql) {
    ultimoError.clear();

    if (sentencia == SQL_NULL_HSTMT) {
        ultimoError = "La sentencia SQL no está inicializada.";
        return false;
    }

    if (preparada) {
        SQLRETURN resultado = SQLFreeStmt(sentencia, SQL_CLOSE);
        if (!SQL_SUCCEEDED(resultado)) {
            guardarError(SQL_HANDLE_STMT, sentencia);
            return false;
        }

        resultado = SQLFreeStmt(sentencia, SQL_RESET_PARAMS);
        if (!SQL_SUCCEEDED(resultado)) {
            guardarError(SQL_HANDLE_STMT, sentencia);
            return false;
        }
    }

    preparada = false;
    parametrosValidos = false;
    valoresTexto.clear();
    valoresEntero.clear();
    indicadores.clear();

    SQLRETURN resultado = SQLPrepareA(
        sentencia,
        reinterpret_cast<SQLCHAR*>(const_cast<char*>(sql.c_str())),
        SQL_NTS
    );

    if (!SQL_SUCCEEDED(resultado)) {
        guardarError(SQL_HANDLE_STMT, sentencia);
        return false;
    }

    SQLSMALLINT cantidadParametros = 0;
    resultado = SQLNumParams(sentencia, &cantidadParametros);

    if (!SQL_SUCCEEDED(resultado)) {
        guardarError(SQL_HANDLE_STMT, sentencia);
        return false;
    }

    valoresTexto.resize(cantidadParametros);
    valoresEntero.resize(cantidadParametros);
    indicadores.resize(cantidadParametros);
    preparada = true;
    parametrosValidos = true;
    return true;
}

void Sentencia::bindTexto(int pos, const string& valor) {
    if (!validarPosicion(pos)) {
        return;
    }

    size_t indice = static_cast<size_t>(pos - 1);
    valoresTexto[indice] = valor;
    indicadores[indice] = static_cast<SQLLEN>(valor.size());

    SQLRETURN resultado = SQLBindParameter(
        sentencia,
        static_cast<SQLUSMALLINT>(pos),
        SQL_PARAM_INPUT,
        SQL_C_CHAR,
        SQL_VARCHAR,
        static_cast<SQLULEN>(valor.empty() ? 1 : valor.size()),
        0,
        const_cast<char*>(valoresTexto[indice].c_str()),
        static_cast<SQLLEN>(valoresTexto[indice].size() + 1),
        &indicadores[indice]
    );

    if (!SQL_SUCCEEDED(resultado)) {
        guardarError(SQL_HANDLE_STMT, sentencia);
        parametrosValidos = false;
    }
}

void Sentencia::bindEntero(int pos, int valor) {
    if (!validarPosicion(pos)) {
        return;
    }

    size_t indice = static_cast<size_t>(pos - 1);
    valoresEntero[indice] = valor;
    indicadores[indice] = 0;

    SQLRETURN resultado = SQLBindParameter(
        sentencia,
        static_cast<SQLUSMALLINT>(pos),
        SQL_PARAM_INPUT,
        SQL_C_SLONG,
        SQL_INTEGER,
        10,
        0,
        &valoresEntero[indice],
        sizeof(valoresEntero[indice]),
        &indicadores[indice]
    );

    if (!SQL_SUCCEEDED(resultado)) {
        guardarError(SQL_HANDLE_STMT, sentencia);
        parametrosValidos = false;
    }
}

bool Sentencia::ejecutar() {
    if (!preparada || !parametrosValidos) {
        if (ultimoError.empty()) {
            ultimoError = "La sentencia no está preparada para ejecutarse.";
        }
        return false;
    }

    SQLRETURN resultado = SQLExecute(sentencia);
    if (!SQL_SUCCEEDED(resultado)) {
        guardarError(SQL_HANDLE_STMT, sentencia);
        return false;
    }

    ultimoError.clear();
    return true;
}

bool Sentencia::siguiente() {
    if (!preparada) {
        ultimoError = "La sentencia no está preparada.";
        return false;
    }

    SQLRETURN resultado = SQLFetch(sentencia);
    if (resultado == SQL_NO_DATA) {
        return false;
    }

    if (!SQL_SUCCEEDED(resultado)) {
        guardarError(SQL_HANDLE_STMT, sentencia);
        return false;
    }

    return true;
}

string Sentencia::leerTexto(int col) {
    if (!preparada || sentencia == SQL_NULL_HSTMT) {
        ultimoError = "La sentencia no está preparada.";
        return "";
    }

    string valor;
    SQLCHAR dato[1024] = { 0 };
    SQLLEN indicador = 0;

    while (true) {
        SQLRETURN resultado = SQLGetData(
            sentencia,
            static_cast<SQLUSMALLINT>(col),
            SQL_C_CHAR,
            dato,
            sizeof(dato),
            &indicador
        );

        if (resultado == SQL_NO_DATA) {
            return valor;
        }

        if (!SQL_SUCCEEDED(resultado)) {
            guardarError(SQL_HANDLE_STMT, sentencia);
            return "";
        }

        if (indicador == SQL_NULL_DATA) {
            return "";
        }

        valor.append(reinterpret_cast<char*>(dato), std::strlen(reinterpret_cast<char*>(dato)));
        if (resultado == SQL_SUCCESS) {
            return valor;
        }
    }
}

int Sentencia::leerEntero(int col) {
    if (!preparada || sentencia == SQL_NULL_HSTMT) {
        ultimoError = "La sentencia no está preparada.";
        return 0;
    }

    SQLINTEGER valor = 0;
    SQLLEN indicador = 0;
    SQLRETURN resultado = SQLGetData(
        sentencia,
        static_cast<SQLUSMALLINT>(col),
        SQL_C_SLONG,
        &valor,
        sizeof(valor),
        &indicador
    );

    if (indicador == SQL_NULL_DATA) {
        return 0;
    }

    if (!SQL_SUCCEEDED(resultado)) {
        guardarError(SQL_HANDLE_STMT, sentencia);
        return 0;
    }

    return static_cast<int>(valor);
}

string Sentencia::getUltimoError() const {
    return ultimoError;
}
