create database Proyecto_UPark;
use Proyecto_UPark;

create table CuentaPerfil (
    id_cuenta int identity (1,1) PRIMARY KEY,
    estado VARCHAR(20),
    fecha_creacion DATE,
    correo VARCHAR(50),
    Usuario varchar(20),
    Contrasena_Hash varchar(255),
    telefono VARCHAR(10),
    nombre VARCHAR(50),
    apellido VARCHAR(50),
    tipo_cuenta VARCHAR(20) -- Para diferenciar Admin, Usuario, Estudiante, DocenteProfesor
);

create table Administradores(
Id_Admin int identity(1,1) primary key,
Nivel_Acceso varchar(20),
FOREIGN KEY (Id_Admin) REFERENCES CuentaPerfil(id_cuenta));

create table Zonas (
Id_Zona int identity(1,1) primary key,
Nombre_Zona varchar(35),
Capacidad_Total int);

create table Operador(
Id_Operador int identity(1,1) primary key,
Estacionamiento varchar(25),
Turno varchar(20),
FOREIGN KEY (Id_Operador) REFERENCES CuentaPerfil(id_cuenta));

---------------------------------------
create table Cajones(
Id_Cajon int identity(1,1) primary key,
Num_cajon int,
Estado varchar(15), -- 'Libre', 'Ocupado', 'Deshabilitado'
Zona_Id int,
Admin_Id int,

foreign key (Zona_Id) references Zonas(Id_Zona),
foreign key (Admin_Id) references Administradores(Id_Admin)
);

CREATE TABLE Beneficiario(
    Id_Beneficiario INT IDENTITY(1,1) PRIMARY KEY,
    Nombre VARCHAR(50) NOT NULL,
    Apellido VARCHAR(50) NOT NULL,
    Periodo VARCHAR(15),
    Tipo_Beneficiario VARCHAR(20),
    Correo VARCHAR(100),
    Estado BIT DEFAULT 1,
    Telefono VARCHAR(10),
    Cajon_Id INT NOT NULL UNIQUE,

    FOREIGN KEY (Cajon_Id)
        REFERENCES Cajones(Id_Cajon)
);

CREATE TABLE Estudiante (
    Id_Beneficiario INT PRIMARY KEY,
    Num_Boleta VARCHAR(20) UNIQUE NOT NULL,

    FOREIGN KEY (Id_Beneficiario)
        REFERENCES Beneficiario(Id_Beneficiario)
);

CREATE TABLE DocenteProfesor (
    Id_Beneficiario INT PRIMARY KEY,
    Num_Empleado VARCHAR(20) UNIQUE NOT NULL,

    FOREIGN KEY (Id_Beneficiario)
        REFERENCES Beneficiario(Id_Beneficiario)
);

create table Vehiculo (
Id_Vehiculo int identity(1,1) primary key,
Placas varchar(7) unique,
Beneficiario_Id Int,
Fabricante varchar(20),
Modelo varchar(20),
Color varchar(20),
Tipo varchar(20),
Estatus bit,

foreign key (Beneficiario_Id) references Beneficiario(Id_Beneficiario)
);

create table Registros(
Id_Registro int identity(1,1) primary key,
FechaHora_Entrada datetime2,
FechaHora_Salida datetime2 null,
Solicitud_Salida bit,
Beneficiario_Id int,
Operador_Id int,
Vehiculo_Id int,

FOREIGN KEY (Vehiculo_Id) REFERENCES Vehiculo(Id_Vehiculo),
foreign key (Beneficiario_Id) references Beneficiario(Id_Beneficiario),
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