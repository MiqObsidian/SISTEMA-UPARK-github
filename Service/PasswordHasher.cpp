#include "PasswordHasher.h"

#include <windows.h>
#include <bcrypt.h>
#include <cctype>
#include <vector>

using namespace std;

static const ULONG TAM_SAL = 16;
static const ULONG TAM_HASH = 32;
static const ULONGLONG ITERACIONES = 600000;

// Bytes -> texto hexadecimal
static string aHex(const vector<UCHAR>& datos) {
    static const char* digitos = "0123456789abcdef";
    string resultado;
    for (UCHAR b : datos) {
        resultado += digitos[b >> 4];
        resultado += digitos[b & 0x0F];
    }
    return resultado;
}

// Texto hexadecimal -> bytes (false si el texto no es hexadecimal valido)
static bool desdeHex(const string& hex, vector<UCHAR>& datos) {
    if (hex.size() % 2 != 0) {
        return false;
    }
    datos.clear();
    for (size_t i = 0; i < hex.size(); i += 2) {
        if (!isxdigit(static_cast<unsigned char>(hex[i])) ||
            !isxdigit(static_cast<unsigned char>(hex[i + 1]))) {
            return false;
        }
        datos.push_back(static_cast<UCHAR>(stoi(hex.substr(i, 2), nullptr, 16)));
    }
    return true;
}

// Deriva la clave con PBKDF2-HMAC-SHA256
static bool derivar(const string& contrasena, const vector<UCHAR>& sal,
                    ULONGLONG iteraciones, vector<UCHAR>& salida) {

    BCRYPT_ALG_HANDLE algoritmo = nullptr;
    NTSTATUS estado = BCryptOpenAlgorithmProvider(&algoritmo, BCRYPT_SHA256_ALGORITHM,
                                                  nullptr, BCRYPT_ALG_HANDLE_HMAC_FLAG);
    if (estado < 0) {
        return false;
    }

    salida.assign(TAM_HASH, 0);

    estado = BCryptDeriveKeyPBKDF2(
        algoritmo,
        reinterpret_cast<PUCHAR>(const_cast<char*>(contrasena.data())),
        static_cast<ULONG>(contrasena.size()),
        const_cast<PUCHAR>(sal.data()),
        static_cast<ULONG>(sal.size()),
        iteraciones,
        salida.data(),
        static_cast<ULONG>(salida.size()),
        0);

    BCryptCloseAlgorithmProvider(algoritmo, 0);
    return estado >= 0;
}

// Generar el hash de una contrasena
string PasswordHasher::hashear(const string& contrasena) {

    vector<UCHAR> sal(TAM_SAL);
    if (BCryptGenRandom(nullptr, sal.data(), TAM_SAL, BCRYPT_USE_SYSTEM_PREFERRED_RNG) < 0) {
        return "";
    }

    vector<UCHAR> hash;
    if (!derivar(contrasena, sal, ITERACIONES, hash)) {
        return "";
    }

    return "pbkdf2$" + to_string(ITERACIONES) + "$" + aHex(sal) + "$" + aHex(hash);
}

// Verificar una contrasena contra el hash guardado
bool PasswordHasher::verificar(const string& contrasena, const string& almacenado) {

    // Separar "pbkdf2$iteraciones$sal$hash"
    vector<string> partes;
    size_t inicio = 0;
    size_t pos;
    while ((pos = almacenado.find('$', inicio)) != string::npos) {
        partes.push_back(almacenado.substr(inicio, pos - inicio));
        inicio = pos + 1;
    }
    partes.push_back(almacenado.substr(inicio));

    if (partes.size() != 4 || partes[0] != "pbkdf2") {
        return false;
    }

    ULONGLONG iteraciones = 0;
    try {
        iteraciones = stoull(partes[1]);
    } catch (...) {
        return false;
    }
    if (iteraciones == 0) {
        return false;
    }

    vector<UCHAR> sal, esperado, calculado;
    if (!desdeHex(partes[2], sal) || !desdeHex(partes[3], esperado)) {
        return false;
    }
    if (sal.empty() || esperado.size() != TAM_HASH) {
        return false;
    }

    if (!derivar(contrasena, sal, iteraciones, calculado)) {
        return false;
    }

    // Comparacion en tiempo constante (no se detiene en la primera diferencia)
    UCHAR diferencia = 0;
    for (size_t i = 0; i < TAM_HASH; i++) {
        diferencia |= static_cast<UCHAR>(esperado[i] ^ calculado[i]);
    }
    return diferencia == 0;
}