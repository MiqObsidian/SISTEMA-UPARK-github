//Estos son include guards, evitan que el archivo ".h" se procese varias veces durante una misma compilalción
#ifndef CONEXION_BD_H
#define CONEXION_BD_H

/*
Ocupamos es libreira porque estamos desarrollando nuestra conexión ODBC en Windows y 
utilizamos las interfaces del sistema operativo para comunicarnos con el controlador 
de SQL Server.
*/
#include <windows.h> // Proporciona definiciones de tipos y estructuras de Windows que son necesarias para trabajar con las interfaces de ODBC en este entorno.

/*
Este encabezado contiene las declaraciones principales de la interfaz ODBC.
Aquí se encuentran las declaraciones fundamentales para administrar los recursos de conexión ODBC.    
*/
#include <sql.h>

/*
Complementa a "sql.h"
Contiene declaraciones adicionales de ODBC, incluyendo funciones y constantes extendidas
*/
#include <sqlext.h>

/*
Estas herramientas nos permitirán configurar el entorno y establecer 
la conexión utilizando una cadena de conexión:

sql.h: contiene las declaraciones fundamentales de ODBC.
sqlext.h: incorpora declaraciones adicionales y extensiones de ODBC.
*/


#include <string>

using std::string;

class ConexionBD {
    private:

    /*
    SQLHENV (SQL Hand Environment - Manejador de Entorno SQL) -> Tipo de dato definido por ODBC 
    Handle (identificador) -> Es una referencia (variable/identificador) que permite trabajar con un recurso 
                              administrado por una biblioteca
    En este caso ODBC es el primer recurso que necesitamos inicializar antes de crear una conexión
    */
    SQLHENV entorno; // Almacena el identificador del entorno ODBC
    //Se reserva el recurso de "entorno" y se guarda su identificador en "entorno"
    //------------------------------------------------------------

    /*
    SQLHDBC (SQL Handle Database Connection - Manejador de conexión a base de datos SQL)
    Mientras que entorno representa el contexto general de ODBC, 
    conexion representa una conexión específica con un servidor de bases de datos.
    */
    SQLHDBC conexion; //Almacena el identificador de la conexión con la base de datos
    // "conexion" representa nuestro canal de comunicación con SQl Server a través de ODBC
    //------------------------------------------------------------

    /*
    ¿Por qué necesitamos esta variable si ya tenemos SQLHDBC conexion?

    Porque:
    "Conexion" -> Almacena el identificador ODBC.
    "Conectado" -> Almacena un estado lógico que podemos consultar fácilmente
    */
    bool conectado; // Variable que indicara si la clase considera que la conexión está establecida
    //------------------------------------------------------------

    string ultimoError; // Almacenará el último mensaje de error que se produsca durante una operación ODBC
    //------------------------------------------------------------

    /*
    Método privado que no devuelve ningun valor, solo recuperara y
    almacenara información de errores generados por ODBC
    PARAMETROS DEL MÉTODO:
        "SQLSMALLINT" es un tipo de dato definido por ODBC que representa un entero pequeño
        y el parámetro "tipoHandle" -> "tipoIdentificador" permitirá indicar qué tipo de recurso
        de ODBC produjo el error.

        "SQLHANDLE" es un tipo genérico de identificador ODBC (tipo de dato universal que sirve
        como contenedor único para almacenar cualquier clase de referencia o manejador)
        Que nos permite indicar sobre qué recurso queremos recuperar la información del error.
    
    Tenemos 2 parametros porque necesitamos saber:
    Qué tipo de recurso produjo el error
    Qué identificador específico corresponde a ese recurso
    */
    void guardarError(SQLSMALLINT tipoHandle, SQLHANDLE handle);
    //------------------------------------------------------------

    public:
    //Constructor
    ConexionBD();
    //------------------------------------------------------------

    //Destructor
    /*
    Su responsabilidad es asegurarse que la conexión se cierre y 
    los recursos ODBC se liberen correctamente.
    */
    ~ConexionBD();
    /*
    Es importante porque los recursos ODBC no deben permanecer reservados innecesariamente
    Si abrimos una conexión, debemos cerrarla cuando ya no la necesitemos.
    */
    //------------------------------------------------------------

    // La clase es dueña de recursos ODBC: no se debe copiar
    /*
    C++ puede generar automáticamente un constructor de copia, pero como en nuestra clase
    tenemos dentificadores de recursos ODBC, no queremos que dos objetos terminen creyendo
    que son propietarios de los mismos recursos.
    */
    ConexionBD(const ConexionBD&) = delete; 
    //Creamos un contructor (pero un constructor de copia)
    // y en el parametro ponemos una referencia constante de tipo "ConexionBD"
    // y con "delete", indicamos que esta operación esta prohibida
    //------------------------------------------------------------

    /*
    Esta línea también prohíbe copiar objetos, pero mediante el operador de asignación.
    */
    ConexionBD& operator=(const ConexionBD&) = delete;



    bool conectar(); //Método será el encargado de establecer la conexión con SQL Server.
    void desconectar(); //Método será responsable de cerrar la conexión con SQL Server y liberar los recursos correspondientes.

    bool estaConectado() const; //Método permite consultar el estado de la conexión
    SQLHDBC getHandle() const; //Método devuelve el identificador de conexión ODBC
    std::string getUltimoError() const; //Método permitirá consultar el último error almacenado en la clase
};

#endif