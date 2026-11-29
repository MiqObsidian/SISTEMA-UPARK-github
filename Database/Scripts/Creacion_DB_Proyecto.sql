
create database Proyecto_UPark;
use Proyecto_UPark;



create table Administradores(
Id_Admin int identity(1,1) primary key, 
Nombre varchar(20),
Apellido varchar (20),
Usuario varchar(20),
Contraseña varchar(20));

create table Zonas (
Id_Zona int identity(1,1) primary key,
Nombre_Zona varchar(35),
Capacidad_Total int);

Create table Operador(
Id_Operador int identity(1,1) primary key,
Nombre varchar(20),
Apellido varchar(20),
Estacionamiento varchar(25),
Usuario Varchar(20),
Contraseña varchar(20));

create table Beneficiario(
Id_Beneficiario int identity(1,1) primary key,
Boleta_Numero_Trabajador int,
Nombre varchar(20),
Apellido varchar(20),
Periodo varchar(15),
Tipo_Beneficiario varchar(20),
Correo varchar(20),
Estado bit, Telefono varchar(10));

---------------------------------------
create table Cajones(
Id_Cajon int primary key,
Num_cajon int,
Ocubabilidad bit,
Deshabilitado bit,
Zona_Id int,
Admin_Id int

foreign key (Zona_Id) references Zonas(Id_Zona),
foreign key (Admin_Id) references Administradores(Id_Admin)
);

create table Vehiculo (
Id_Vehiculo int identity(1,1) primary key,
Placas varchar(7),
Beneficiario_Id Int,
Fabricante varchar(20),
Modelo varchar(20),
Color varchar(20),
Cajon_Id int,
Estatus bit

foreign key (Beneficiario_Id) references Beneficiario(Id_Beneficiario),
foreign key (Cajon_Id) references Cajones(Id_Cajon)
);

create table Registros(
Id_Registro int identity(1,1) primary key,
Fecha date,
Hora_Entrada time, 
Hora_salida time,
Tiempo_Total int,
Esatdo_Solicitud_Salida bit,
Vehiculo_Id int,
Operador_Id int

foreign key (Vehiculo_Id) references Vehiculo(Id_Vehiculo),
foreign key (Operador_Id) references Operador(Id_Operador)
);

create table Incidencias(
Id_Incidencias int identity(1,1) primary key,
Tipo_Incidencia varchar(200),
Descripcion varchar(200),
Estado bit,
Fecha_Creacion date,
Registro_Id int,
Operador_Id int,

foreign key (Registro_Id) references Registros(Id_Registro),
foreign key (Operador_Id) references Operador(Id_Operador)
);



-- Consultar todas las tablas
SELECT
    TABLE_NAME AS NombreTabla
FROM INFORMATION_SCHEMA.TABLES
WHERE TABLE_TYPE = 'BASE TABLE'
ORDER BY TABLE_NAME;





SELECT
    TABLE_NAME AS Tabla,
    COLUMN_NAME AS Columna,
    DATA_TYPE AS TipoDato,
    CHARACTER_MAXIMUM_LENGTH AS Longitud,
    IS_NULLABLE AS PermiteNulos
FROM INFORMATION_SCHEMA.COLUMNS
ORDER BY TABLE_NAME, ORDINAL_POSITION;



SELECT
    fk.name AS NombreRelacion,
    OBJECT_NAME(fk.parent_object_id) AS TablaOrigen,
    COL_NAME(
        fkc.parent_object_id,
        fkc.parent_column_id
    ) AS ColumnaOrigen,
    OBJECT_NAME(fk.referenced_object_id) AS TablaDestino,
    COL_NAME(
        fkc.referenced_object_id,
        fkc.referenced_column_id
    ) AS ColumnaDestino
FROM sys.foreign_keys AS fk
INNER JOIN sys.foreign_key_columns AS fkc
    ON fk.object_id = fkc.constraint_object_id
ORDER BY TablaOrigen;



SELECT COUNT(*) AS TotalBeneficiarios
FROM Beneficiario;

SELECT TOP 5
    Id_Beneficiario,
    Nombre,
    Apellido
FROM Beneficiario;





INSERT INTO Beneficiario (
    Boleta_Numero_Trabajador,
    Nombre,
    Apellido,
    Periodo,
    Tipo_Beneficiario,
    Correo,
    Estado,
    Telefono
)
VALUES (
    2025630123,
    'Carlos',
    'Hernandez',
    '2026-2027',
    'Estudiante',
    'carlos@ipn.mx',
    1,
    '5512345678'
);