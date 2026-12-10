/*
SERA LA RESPONSABLE DE ESTABLECER LA CONEXIÓN ENTRE EL BAKEND DE C++ Y SQL Server

NO HARA CONSULTAS ESPECIFICAS A CADA TABLA, SOLO ESTABLECERA Y ADMINISTRARA LA CONEXIÓN
*/

#include "ConexionBD.h"
#include <cstdlib> // Ayuda a obtener de manera externa y segura la cadena de conexión SQL Server a travez de variables de entorno
/*
Sirve para que el código pueda leer la dirección y la llave secreta para entrar a la base de datos
sin que estén escritas en los archivos ".h" y ".cpp".
*/

using std::string;

//Constructor
/*
Inicializar los atributos en NULL (VACIO)
*/
ConexionBD::ConexionBD(): entorno(SQL_NULL_HENV), conexion(SQL_NULL_HDBC), conectado(false) {}


//Destructor
/*
Se ejecuta cuando el objeto deja de existir
LLama al método desconectar(), esto para liberar recursos en ODBC, aunque olvides cerrar la conexión
*/
ConexionBD::~ConexionBD() {
    desconectar();
}

//------------------------------------------------------------
// Lee TODOS los mensajes de error que ODBC dejó en un handle
//------------------------------------------------------------

//Llamamos a la función "guardarError()"
/*
Recibe de qué tipo es el handle donde ocurrió el error (entorno o conexión)
y el handle mismo.
*/
void ConexionBD::guardarError(SQLSMALLINT tipoHandle, SQLHANDLE handle) {
    /*
    SQLCHAR -> Alias definido por ODBC para asignar "unsigned char" (1 byte por carácter)
    6 -> Mide 6 el char porque el estándar SQL define que todos los códigosSQLSTATE tienen exactamente 5 caracteres alfanuméricos
    (los primeros 2 indican la categoría del error y los otros 3 la subcategoría). El sexto espacio lo reserva ODBC para poner el carácter nulo
    '\0' que marca el final de la cadena
    */
    SQLCHAR estado[6];

    /*
    1024 -> Mide 1024 por que los mensajes de ODBC suelen incluir varias capas de origen:
    ejemplo: [Microsoft][ODBC Driver 17 for SQL Server][SQL Server]Error al iniciar sesión...
    1024 bytes da margen suficiente para que quepa todo el texto sin cortarse, dejando 1 byte 
    para el '\0' final
    */
    SQLCHAR mensaje[1024];

    /*
    SQLINTEGER -> Equivale a un entero de 32 bits con signo
    codigoNativo -> Guarda El número del error interno de SQL Server 
    */
    SQLINTEGER codigoNativo;

    /*
    SQLSMALLINT -> Equivalente a un entero corto de 16 bits con signo (short)
    longitud -> Guarda cuántos caracteres tiene el mensaje original antes del carácter nulo
    */
    SQLSMALLINT longitud;

    // Borra el error anterior, para no mezclar mensajes viejos con los nuevos.
    ultimoError.clear(); // El método viene de la clase std::string


    SQLSMALLINT i = 1;
    
    //------------------------------------------------------------
    //Este bucle lee uno por uno los mensajes de error o diagnóstico guardados por ODBC en un handle
    //y los va acumulando en "ultimoError" hasta que ya no haya más.
    //------------------------------------------------------------

    /*
    SQLGetDiagRec -> Función de la API de ODBC
    SQLGetDiagRec -> ¿Que hace? = Consulta el registro (error o advertencia) número "i" asociado a un handle
                     Y en cada vuelta hace esto:
                     Escribe el código de estado en "estado"
                     El número de error del motor en "codigoNativo" (con &codigoNativo)
                     El texto del error en "mensaje"
                     La longitud del mensaje en "&longitud"
    == SQL_SUCCESS -> Comprueba que la lectura del registro "i" fue exitosa y que existe un mensaje.
                    Cuando ya no hay más mensajes guardados, "SQLGetDiagRec" devuelve "SQL_NO_DATA"
                    y el ciclo while termina
    */
    while (SQLGetDiagRec(tipoHandle, handle, i, estado, &codigoNativo, mensaje, sizeof(mensaje), &longitud) == SQL_SUCCESS) {
        ultimoError += "[" + string(reinterpret_cast<char*>(estado)) + "] "+ string(reinterpret_cast<char*>(mensaje)) + "\n";
        i++;
    }
}


bool ConexionBD::conectar() {
    /*
    Si ya estás conectado, no vuelve a crear nada
    y devuelve true. Evita duplicar handles.
    */
    if (conectado) {
        return true;
    }


    // La cadena de conexión viene de una variable de entorno, no del código




    /*
CADENA DE CONEXION: VARIABLE DE ENTORNO UPARK_CONN_STR

La cadena de conexion a SQL Server NO se escribe en el codigo. Se lee de la
variable de entorno UPARK_CONN_STR con std::getenv(). El nombre lo elegimos
nosotros (UPARK = proyecto, CONN = connection, STR = string); no es un estandar
de ODBC ni de Windows, pero debe ser IGUAL en el codigo y en la terminal.

POR QUE SE USA UNA VARIABLE DE ENTORNO
- Evita guardar datos del servidor (y credenciales, si las hubiera) en el
  codigo fuente, que se sube al repositorio de GitHub.
- Cada persona define su propia cadena en su equipo, con su propio servidor.
- Si la variable no existe, conectar() falla con el mensaje:
  "La variable de entorno UPARK_CONN_STR no esta definida."

CADENA UTILIZADA (autenticacion de Windows, sin usuario ni contrasena)
Driver={ODBC Driver 18 for SQL Server};Server=localhost;
Database=Proyecto_UPark;Trusted_Connection=yes;TrustServerCertificate=yes;

- Server=localhost: instancia predeterminada (servicio MSSQLSERVER). Si fuera una
  instancia con nombre seria localhost\NOMBRE y requeriria SQL Server Browser.
- Trusted_Connection=yes: usa la cuenta de Windows del usuario.
- TrustServerCertificate=yes: el Driver 18 cifra por defecto y un servidor local
  normalmente no tiene certificado confiable.

OPCION 1: SOLO PARA LA TERMINAL ACTUAL (PowerShell)
Se pierde al cerrar la ventana. Util para probar cambios en la cadena.

  $env:UPARK_CONN_STR = 'Driver={ODBC Driver 18 for SQL Server};Server=localhost;Database=Proyecto_UPark;Trusted_Connection=yes;TrustServerCertificate=yes;'

OPCION 2: PERMANENTE PARA EL USUARIO DE WINDOWS (se ejecuta una sola vez)
Solo aplica a terminales NUEVAS: hay que cerrar y volver a abrir la terminal
y VS Code despues de ejecutarlo.

  setx UPARK_CONN_STR "Driver={ODBC Driver 18 for SQL Server};Server=localhost;Database=Proyecto_UPark;Trusted_Connection=yes;TrustServerCertificate=yes;"

COMPROBAR QUE QUEDO DEFINIDA (en una terminal nueva)

  echo $env:UPARK_CONN_STR

SI SE USA USUARIO Y CONTRASENA DE SQL SERVER
Agregar UID=...;PWD=...; en la cadena y NO guardar la contrasena de forma
permanente ni subirla a Git: definirla solo por sesion con $env: .
*/




    /*
    getenv -> Función de la biblioteca estándar de C++ (definida en <cstdlib>)
              busca una variable de entorno por su nombre y devuelve su valor como texto.
    UPARK_CONN_STR -> Es la variable de entorno que defini y se llama asi por:
                        UPARK -> Nombre del proyecto
                        CONN -> connection .
                        STR -> string
    
    */
    const char* cadena = std::getenv("UPARK_CONN_STR");
    if (cadena == nullptr) {
        ultimoError = "La variable de entorno UPARK_CONN_STR no esta definida.";
        return false;
    }

    // 1. Entorno ODBC - Se inicializa el entorno de ODBC


    /*
    SQLAllocHandle -> Funcíon de ODBC = Le pide al administrador de controladores que reserve memoria e inicializa un recurso interno (handle)
    SQL_HANDLE_ENV -> Indica que el recurso a generar es un entorno 
    SQL_NULL_HANDLE -> Como el entorno es el nivel más alto , no tiene un handle padre por encima; por eso se pasa un NULL= SQL_NULL_HANDLE
    &entorno -> Se pasa la dirección de memoria de la variable "entorno", para que ODBC escriba ahí el identificador del entorno
    SQLRETURN ret -> Guarda el código de estado que devuelve "SQLAllocHandle" (resultado puede ser: SQL_SUCCESS/SQL_ERROR)

    */
    SQLRETURN ret = SQLAllocHandle(SQL_HANDLE_ENV, SQL_NULL_HANDLE, &entorno);
    if (!SQL_SUCCEEDED(ret)) { //Entra al if si no tuvo exito
        ultimoError = "No se pudo crear el entorno ODBC.";
        entorno = SQL_NULL_HENV; // Asegura que "entorno" quede marcado como handle de entorno nulo/inválido si la asignación falló
        return false; // Aborta "conectar()" de inmediato reportando que no se pudo conectar.
    }

    // 2. Pedir comportamiento ODBC 3.x


    /*
    ret -> Guarda el código de resultado para comprobar después con SQL_SUCCEEDED(ret) si el atributo se aplicó bien.
    entorno -> Es el handle de entorno que creamos en el punto 1
    SQL_ATTR_ODBC_VERSION -> Constante de ODBC que identica la ersión de ODBC
                             Al pasarla a SQLSetEnvAttr, le dices al administrador de controladores de Windows o Linux bajo qué reglas de comportamiento
                             y compatibilidad debe operar tu programa
    reinterpret_cast<SQLPOINTER>(SQL_OV_ODBC3)
        SQL_OV_ODBC3 -> Indica que quiere usar la interfaz ODBC 3.x
        "SQLSetEnvAttr" recibe un valor genérico de tipo puntero "SQLPOINTER", pero "SQL_OV_ODBC3" es una constante entera/numérica.
        reinterpret_cast<SQLPOINTER> -> Convierte ese valor numérico al tipo "SQLPOINTER" que exige la función sin cambiar el valor en sí
     0 -> Longitud del valor; se pasa 0 porque "SQL_OV_ODBC3" es numérico, no texto
    */
    ret = SQLSetEnvAttr(entorno, SQL_ATTR_ODBC_VERSION, reinterpret_cast<SQLPOINTER>(SQL_OV_ODBC3), 0);
    //Si falla, lee el error del entorno, libera lo que ya se creó con "desconectar()" y devuelve false.
    if (!SQL_SUCCEEDED(ret)) { // Verifica el código de retorno "ret" es verdadero cuando el resultado indica éxito (SQL_SUCCESS o SQL_SUCCESS_WITH_INFO)
        guardarError(SQL_HANDLE_ENV, entorno); // Consulta los registros de diagnóstico de ODBC asociados al handle de "entorno" y guarda el mensaje detallado
        desconectar();
        return false; // Sale de "conectar()" indicando que la conexión no se pudo establecer.
    }

    // 3. Handle de conexión


    /*
    SQLAllocHandle -> Solicita al administrador de controladores que cree un nuevo recurso interno de ODBC.
    SQL_HANDLE_DBC -> Indica que el recurso a crear es una conexión a base de datos (intermediario entre el entorno y una cosulta/sentencia)
    entorno -> Es el handle padre (Porque estamos haciendo una conexión y una conexión pertenece a un entorno)
    &conexion -> Pasa la dirección de memoria de la variable "conexion" para que ODBC guarde ahí el identificador de la conexión
    */
    ret = SQLAllocHandle(SQL_HANDLE_DBC, entorno, &conexion);
    if (!SQL_SUCCEEDED(ret)) {
        guardarError(SQL_HANDLE_ENV, entorno);
        conexion = SQL_NULL_HDBC; // Marca "conexion" como handle de conexión nulo/inválido.
        desconectar();
        return false;
    }

    // 4. Conectar al servidor

    /*
    Cuando SQLDriverConnect termina de conectarse, el controlador puede
    escribir aquí la cadena de conexión final completada
    */
    SQLCHAR salida[1024]; // Arreglo de 1024 bytes de tipo "SQLCHAR"

    SQLSMALLINT longitudSalida; // Aqui se escribira cuántos caracteres útiles colocó dentro de "salida"

    /*
    conexion -> Handle de conexión
    nullptr -> Ventana padre en Windows, se pasa "nullptr" orque no se asocia a una ventana específica.
    reinterpret_cast<SQLCHAR*>(const_cast<char*>(cadena)) -> Como "SQLDriverConnect" espera un puntero, no una constante
                                                             Entonces "const_cast" es un operador que quita el calificador "const" y pasa de "const char*" c "char*"
                                                             y despues "reinterpret_cast<SQLCHAR*>" adapta el tipo de puntero al que exige ODBC.
    SQL_NTS -> Siggnifica Null-Terminated String. Con esto le indicamos a ODBC que la cadena termina en "\0" y que calcule su longitud automáticamente en lugar de pasar un número fijo
    salida y sizeof(salida) -> Aqui se escribirá la cadena de conexión resultante y su tamaño total en bytes, para evitar desbordamientos
    &longitudSalida -> Dirección de "longitudSalida" para recibir la longitud del texto escrito en "salida"
    SQL_DRIVER_NOPROMPT -> Indica al controlador que no abra ventanas emergentes pidiendo servidor, usuario o contraseña si faltan datos o falla la autenticación;
                           simplemente intenta conectar con lo que trae la cadena y devuelve error si no basta.
    */
    ret = SQLDriverConnect(conexion, nullptr, reinterpret_cast<SQLCHAR*>(const_cast<char*>(cadena)), SQL_NTS, salida, sizeof(salida), &longitudSalida, SQL_DRIVER_NOPROMPT);
    if (!SQL_SUCCEEDED(ret)) {
        guardarError(SQL_HANDLE_DBC, conexion);
        desconectar();
        return false;
    }

    // Si todo sale bien 
    conectado = true; // Actualiza el estado del objeto "ConexionBD" para registrar que actualmente hay una sesión/conexión activa y abierta
    return true; // Termina la ejecución de "conectar()"" y le devuelve true como señal de que la conexión se logró sin errores
}

// Libera en orden inverso a como se creó
void ConexionBD::desconectar() {

    // Cerrar la sesión activa si estaba conectada

    /*
    Si hay una conexión activa, la cierra con SQLDisconnect y actualiza la bandera.
    SQLDisconnect -> Cierra la conexión física/lógica con el servidor de base de datos asociada a "conexion"
    */
    if (conectado) {
        SQLDisconnect(conexion);
        conectado = false;
    }
    // Liberar el handle de conexión

    // Debe hacerse antes de liberar entorno, porque la conexión depende de él.
    /*
    
    */
    if (conexion != SQL_NULL_HDBC) { // Comprueba que "conexion" tenga un handle válido y no haya sido ya liberado o dejado nulo
        SQLFreeHandle(SQL_HANDLE_DBC, conexion); // Libera la memoria y los recursos internos del handle de conexión
        conexion = SQL_NULL_HDBC; // Reinicia el handle a nulo para evitar liberar dos veces el mismo recurso o usarlo por error
    }

    // Liberar el handle de entorno

    /*
    
    */
    if (entorno != SQL_NULL_HENV) { // Verifica que exista un handle de entorno válido
        SQLFreeHandle(SQL_HANDLE_ENV, entorno); // Libera el recurso de entorno de ODBC al final de todo, cuando ya no quedan conexiones asociadas a él
        entorno = SQL_NULL_HENV; // Deja "entorno" marcado como nulo para mantener el objeto en un estado limpio y seguro
    }
}


//Getters

// Devuelven el estado, el handle de la conexión y el último mensaje de error
// Llevan const porque solo consultan, no modifican el objeto.

bool ConexionBD::estaConectado() const {
    return conectado;
}

SQLHDBC ConexionBD::getHandle() const {
    return conexion;
}

string ConexionBD::getUltimoError() const {
    return ultimoError;
}