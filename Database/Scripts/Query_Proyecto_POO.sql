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
Id_Admin int primary key,
Nivel_Acceso varchar(20),
FOREIGN KEY (Id_Admin) REFERENCES CuentaPerfil(id_cuenta));

create table Zonas (
Id_Zona int identity(1,1) primary key,
Nombre_Zona varchar(35),
Capacidad_Total int);

create table Operador(
Id_Operador int primary key,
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
Seccion varchar(10) NOT NULL CONSTRAINT DF_Cajones_Seccion DEFAULT 'A',
Fila int NOT NULL CONSTRAINT DF_Cajones_Fila DEFAULT 1,

foreign key (Zona_Id) references Zonas(Id_Zona),
foreign key (Admin_Id) references Administradores(Id_Admin),
CONSTRAINT CK_Cajones_Fila CHECK (Fila > 0),
CONSTRAINT CK_Cajones_Seccion CHECK (LEN(LTRIM(RTRIM(Seccion))) BETWEEN 1 AND 10)
);

CREATE TABLE Beneficiario(
    Id_Beneficiario INT PRIMARY KEY,
    Periodo VARCHAR(15),
    Periodo_Inicio DATE,
    Periodo_Fin DATE,
    Tipo_Beneficiario VARCHAR(20),
    Cajon_Id INT NULL,

    FOREIGN KEY (Id_Beneficiario) REFERENCES CuentaPerfil(id_cuenta),
    FOREIGN KEY (Cajon_Id) REFERENCES Cajones(Id_Cajon)
);

CREATE UNIQUE INDEX UX_Beneficiario_Cajon_Id_NotNull
    ON Beneficiario(Cajon_Id)
    WHERE Cajon_Id IS NOT NULL;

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


-- 1. Cuentas en CuentaPerfil (id_cuenta 1 = Admin, 2 = Operador, 3 = Estudiante, 4 = Docente)
INSERT INTO CuentaPerfil (estado, fecha_creacion, correo, Usuario, Contrasena_Hash, telefono, nombre, apellido, tipo_cuenta)
VALUES 
('Activo', GETDATE(), 'admin@ipn.mx', 'admin1', 'hash_de_prueba', '5511111111', 'Ana', 'Lopez', 'Admin'),
('Activo', GETDATE(), 'operador@ipn.mx', 'oper1', 'hash_de_prueba', '5522222222', 'Luis', 'Perez', 'Operador'),
('Activo', GETDATE(), 'carlos@ipn.mx', 'carlos23', 'hash_de_prueba', '5512345678', 'Carlos', 'Hernandez', 'Estudiante'),
('Activo', GETDATE(), 'docente@ipn.mx', 'docente1', 'hash_de_prueba', '5533333333', 'Maria', 'Gomez', 'DocenteProfesor');

-- 2. Administrador (Id_Admin = 1, apunta a Ana Lopez)
INSERT INTO Administradores (Id_Admin, Nivel_Acceso) 
VALUES (1, 'Total');

-- 3. Operador (Id_Operador = 2, apunta a Luis Perez)
INSERT INTO Operador (Id_Operador, Estacionamiento, Turno) 
VALUES (2, 'Principal', 'Matutino');

-- 4. Zonas y Cajones (Id_Cajon 1 y 2)
INSERT INTO Zonas (Nombre_Zona, Capacidad_Total) 
VALUES ('Zona A', 50);

INSERT INTO Cajones (Num_cajon, Estado, Zona_Id, Admin_Id) 
VALUES 
(1, 'Ocupado', 1, 1),
(2, 'Ocupado', 1, 1);

-- 5. Beneficiarios (Id_Beneficiario 3 = Estudiante, 4 = DocenteProfesor)
INSERT INTO Beneficiario (Id_Beneficiario, Periodo, Tipo_Beneficiario, Cajon_Id)
VALUES 
(3, '2026-2027', 'Estudiante', 1),
(4, '2026-2027', 'DocenteProfesor', 2);

-- 6. Subtipos: Estudiante (boleta 2025630123) y DocenteProfesor
INSERT INTO Estudiante (Id_Beneficiario, Num_Boleta) 
VALUES (3, '2025630123');

INSERT INTO DocenteProfesor (Id_Beneficiario, Num_Empleado) 
VALUES (4, 'EMP-9876');

-- 7. Vehículos asociados a los beneficiarios
INSERT INTO Vehiculo (Placas, Beneficiario_Id, Fabricante, Modelo, Color, Tipo, Estatus)
VALUES 
('ABC1234', 3, 'Nissan', 'Versa', 'Rojo', 'Sedan', 1),
('DEF5678', 4, 'Toyota', 'Corolla', 'Gris', 'Sedan', 1);




select b.Id_Beneficiario, cp.nombre, c.Num_cajon, e.Num_Boleta, d.Num_Empleado
from Beneficiario b
left join CuentaPerfil cp on b.Id_Beneficiario = cp.id_cuenta
left join Cajones c on b.Cajon_Id = c.Id_Cajon
left join Estudiante e on b.Id_Beneficiario = e.Id_Beneficiario
left join DocenteProfesor d on b.Id_Beneficiario = d.Id_Beneficiario;



select Id_Beneficiario, Periodo, Periodo_Inicio, Periodo_Fin from Beneficiario;

update Beneficiario
set Periodo_Inicio = '2026-08-01', Periodo_Fin = '2027-07-31'
where Id_Beneficiario IN (3, 4);


insert into Cajones (Num_cajon, Estado, Zona_Id, Admin_Id) values (3, 'Libre', 1, 1);

insert into Cajones (Num_cajon, Estado, Zona_Id, Admin_Id) values (4, 'Libre', 1, 1);
insert into Cajones (Num_cajon, Estado, Zona_Id, Admin_Id) values (5, 'Deshabilitado', 1, 1);

use Proyecto_UPark;

-- Los beneficiarios pueden quedar pendientes de periodo y cajon.
DECLARE @uniqueCajon SYSNAME;
SELECT TOP 1 @uniqueCajon = kc.name
FROM sys.key_constraints kc
JOIN sys.index_columns ic
  ON ic.object_id = kc.parent_object_id AND ic.index_id = kc.unique_index_id
JOIN sys.columns col
  ON col.object_id = ic.object_id AND col.column_id = ic.column_id
WHERE kc.parent_object_id = OBJECT_ID('dbo.Beneficiario')
  AND kc.type = 'UQ' AND col.name = 'Cajon_Id';

IF @uniqueCajon IS NOT NULL
    EXEC('ALTER TABLE dbo.Beneficiario DROP CONSTRAINT ' + QUOTENAME(@uniqueCajon));

ALTER TABLE Beneficiario ALTER COLUMN Periodo_Inicio DATE NULL;
ALTER TABLE Beneficiario ALTER COLUMN Periodo_Fin DATE NULL;
ALTER TABLE Beneficiario ALTER COLUMN Cajon_Id INT NULL;

IF NOT EXISTS (
    SELECT 1 FROM sys.indexes
    WHERE object_id = OBJECT_ID('dbo.Beneficiario')
      AND name = 'UX_Beneficiario_Cajon_Id_NotNull'
)
    CREATE UNIQUE INDEX UX_Beneficiario_Cajon_Id_NotNull
        ON dbo.Beneficiario(Cajon_Id)
        WHERE Cajon_Id IS NOT NULL;

----------------------------------------------------------------------------------------------------------------------

GO
SELECT DB_NAME() AS BaseActual;
SELECT TABLE_SCHEMA, TABLE_NAME
FROM INFORMATION_SCHEMA.TABLES
WHERE TABLE_NAME = 'Beneficiario';


SELECT
    COALESCE(e.Num_Boleta, d.Num_Empleado) AS Identificador,
    cp.nombre + ' ' + cp.apellido AS Beneficiario,
    v.Placas
FROM Beneficiario b
JOIN CuentaPerfil cp ON cp.id_cuenta = b.Id_Beneficiario
LEFT JOIN Estudiante e ON e.Id_Beneficiario = b.Id_Beneficiario
LEFT JOIN DocenteProfesor d ON d.Id_Beneficiario = b.Id_Beneficiario
JOIN Vehiculo v ON v.Beneficiario_Id = b.Id_Beneficiario AND v.Estatus = 1
WHERE cp.estado = 'Activo'
  AND CAST(GETDATE() AS date) BETWEEN b.Periodo_Inicio AND b.Periodo_Fin
  AND (e.Num_Boleta IS NOT NULL OR d.Num_Empleado IS NOT NULL)
  AND NOT EXISTS (
      SELECT 1
      FROM Registros r
      WHERE r.Beneficiario_Id = b.Id_Beneficiario
        AND r.FechaHora_Salida IS NULL
  )
ORDER BY Identificador;


----------------------------------------------------------------------------------------------------------------------

GO

DECLARE @OperadorId INT =
    (SELECT TOP (1) Id_Operador FROM Operador ORDER BY Id_Operador);
DECLARE @BeneficiarioId INT, @VehiculoId INT, @CajonId INT, @Folio INT;

IF @OperadorId IS NULL
    THROW 51000, 'No hay operadores registrados.', 1;

SELECT TOP (1)
    @BeneficiarioId = b.Id_Beneficiario,
    @VehiculoId = v.Id_Vehiculo,
    @CajonId = c.Id_Cajon
FROM Beneficiario b
JOIN CuentaPerfil cp ON cp.id_cuenta = b.Id_Beneficiario
JOIN Vehiculo v ON v.Beneficiario_Id = b.Id_Beneficiario
JOIN Cajones c ON c.Id_Cajon = b.Cajon_Id
WHERE cp.estado = 'Activo'
  AND v.Estatus = 1
  AND c.Estado = 'Libre'
  AND NOT EXISTS (
      SELECT 1
      FROM Registros r
      WHERE r.Beneficiario_Id = b.Id_Beneficiario
        AND r.FechaHora_Salida IS NULL
  )
ORDER BY b.Id_Beneficiario, v.Id_Vehiculo;

IF @BeneficiarioId IS NULL
    THROW 51001, 'No se encontró un beneficiario con vehículo y cajón libre, sin estancia activa.', 1;

BEGIN TRY
    BEGIN TRANSACTION;

    INSERT INTO Registros
        (FechaHora_Entrada, FechaHora_Salida, Solicitud_Salida,
         Beneficiario_Id, Operador_Id, Vehiculo_Id)
    VALUES
        (SYSDATETIME(), NULL, 0, @BeneficiarioId, @OperadorId, @VehiculoId);

    SET @Folio = SCOPE_IDENTITY();

    UPDATE Cajones
    SET Estado = 'Ocupado'
    WHERE Id_Cajon = @CajonId;

    COMMIT TRANSACTION;
END TRY
BEGIN CATCH
    IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
    THROW;
END CATCH;

SELECT @Folio AS Folio,
       v.Placas,
       z.Nombre_Zona AS Zona,
       r.FechaHora_Entrada,
       CONVERT(date, r.FechaHora_Entrada) AS FechaParaElFiltro
FROM Registros r
JOIN Vehiculo v ON v.Id_Vehiculo = r.Vehiculo_Id
JOIN Beneficiario b ON b.Id_Beneficiario = r.Beneficiario_Id
JOIN Cajones c ON c.Id_Cajon = b.Cajon_Id
JOIN Zonas z ON z.Id_Zona = c.Zona_Id
WHERE r.Id_Registro = @Folio;