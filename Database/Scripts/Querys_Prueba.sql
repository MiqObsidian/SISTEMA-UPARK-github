use Proyecto_UPark;

-- 1. Cuentas del personal (ids 1 y 2 = administradores, ids 3 y 4 = operadores)
Insert into CuentaPerfil(estado, fecha_creacion, correo, Usuario, telefono, nombre, apellido, tipo_cuenta)
values  ('Activo', '2026-08-10', 'cmendoza@ipn.mx', 'cmendoza', '5511223344', 'Carlos', 'Mendoza', 'Admin'),
        ('Activo', '2026-08-10', 'lgomez@ipn.mx', 'lgomez', '5522334455', 'Laura', 'Gomez', 'Admin'),
        ('Activo', '2026-08-12', 'jramirez@ipn.mx', 'jramirez', '5533445566', 'Jorge', 'Ramirez', 'Operador'),
        ('Activo', '2026-08-12', 'sherrera@ipn.mx', 'sherrera', '5544556677', 'Sofia', 'Herrera', 'Operador');

-- 2. Administradores (Id_Admin = id_cuenta 1 y 2)
Insert into Administradores(Id_Admin, Nivel_Acceso)
values  (1, 'Total'),
        (2, 'Total');

-- 3. Operadores (Id_Operador = id_cuenta 3 y 4, asignados a zonas del RF-06)
Insert into Operador(Id_Operador, Estacionamiento)
values  (3, 'Pesados'),
        (4, 'Ingenieria');

-- 4. Zonas reales definidas en RF-06 y RD-01
Insert into Zonas(Nombre_Zona, Capacidad_Total)
values  ('Pesados', 180),
        ('Ingenieria', 90),
        ('Graduados', 50),
        ('Sociales', 60);

-- 5. Cajones por zona (Id_Cajon es automatico; estado segun RF-12)
Insert into Cajones(Num_cajon, Estado, Zona_Id, Admin_Id)
values  (101, 'Libre', 1, 1),          -- Zona Pesados (Alumnos)
        (102, 'Ocupado', 1, 1),        -- Zona Pesados (Alumnos), Ana esta dentro
        (103, 'Deshabilitado', 1, 1),  -- Cajon fuera de servicio por mantenimiento
        (201, 'Libre', 2, 2),          -- Zona Ingenieria (Personal/Docentes)
        (301, 'Libre', 3, 2);          -- Zona Graduados

-- 6. Beneficiarios: primero su cuenta (ids 5 a 8) y despues el beneficiario con ese mismo id
Insert into CuentaPerfil(estado, fecha_creacion, correo, telefono, nombre, apellido, tipo_cuenta)
values  ('Activo', '2026-08-10', 'ltorres@alumno.ipn.mx', '5512345678', 'Luis', 'Torres', 'Estudiante'),
        ('Activo', '2026-08-10', 'avargas@alumno.ipn.mx', '5587654321', 'Ana', 'Vargas', 'Estudiante'),
        ('Activo', '2026-08-10', 'rsilva@ipn.mx', '5544332211', 'Roberto', 'Silva', 'Docente'),
        ('Activo', '2026-08-10', 'erios@alumno.ipn.mx', '5599887766', 'Elena', 'Rios', 'Estudiante');

-- Cajon_Id es UNIQUE: 1 cajon semestral por beneficiario segun RF-09
Insert into Beneficiario(Id_Beneficiario, Periodo, Periodo_Inicio, Periodo_Fin, Tipo_Beneficiario, Cajon_Id)
values  (5, '2026-2', '2026-08-10', '2027-01-31', 'Estudiante', 1),
        (6, '2026-2', '2026-08-10', '2027-01-31', 'Estudiante', 2),
        (7, '2026-2', '2026-08-10', '2027-01-31', 'Docente', 4),
        (8, '2026-2', '2026-08-10', '2027-01-31', 'Estudiante', 5);

-- 7. Subtipos de Beneficiario (Herencia hacia Estudiante y DocenteProfesor)
Insert into Estudiante(Id_Beneficiario, Num_Boleta)
values  (5, '2025601234'),
        (6, '2025605678'),
        (8, '2025609012');

Insert into DocenteProfesor(Id_Beneficiario, Num_Empleado)
values  (7, 'EMP00987');

-- 8. Vehiculos (Hasta 3 vehiculos por beneficiario segun RF-04; "No especificado" en opcionales vacios)
Insert into Vehiculo(Placas, Beneficiario_Id, Fabricante, Modelo, Color, Tipo, Estatus)
values  ('ABC123A', 5, 'Nissan', 'Versa', 'Blanco', 'Sedan', 1),
        ('DEF456B', 5, 'Chevrolet', 'Aveo', 'Gris', 'Sedan', 1),
        ('GHI789C', 6, 'Volkswagen', 'Jetta', 'Negro', 'Sedan', 1),
        ('JKL012D', 7, 'Toyota', 'Corolla', 'Plata', 'Sedan', 1),
        ('MNO345E', 7, 'No especificado', 'No especificado', 'No especificado', 'No especificado', 1);

-- 9. Registros de estancias (Operador_Id corresponde a id_cuenta 3 y 4)
Insert into Registros(FechaHora_Entrada, FechaHora_Salida, Solicitud_Salida, Beneficiario_Id, Operador_Id, Vehiculo_Id)
values  ('2026-10-22 07:15:00', '2026-10-22 13:30:00', 1, 5, 3, 1),
        ('2026-10-22 08:00:00', null, 0, 6, 3, 3), -- Estancia activa dentro del plantel
        ('2026-10-22 09:10:00', '2026-10-22 15:10:00', 1, 7, 4, 4);

-- 10. Incidencias operativas (Categorias definidas en RF-11; Estado 1 = Abierta, 0 = Resuelta)
Insert into Incidencias(Tipo_Incidencia, Descripcion, Estado, Fecha_Creacion, Registro_Id, Operador_Id)
values  ('Error de placa', 'El operador capturo un digito erroneo al validar el ingreso en caseta de Pesados', 1, '2026-10-22', 1, 3),
        ('Cambio de cajon', 'Solicitud de reasignacion temporal por obstruccion fisica en el cajon asignado', 0, '2026-10-22', 3, 4);

-- Consulta 1: Validar estancia activa antes de permitir ingreso (RF-05)
select r.Id_Registro, b.Id_Beneficiario, cb.nombre, cb.apellido, b.Tipo_Beneficiario, v.Placas, z.Nombre_Zona as "Zona", c.Num_cajon as "Cajon", r.FechaHora_Entrada
from Registros as r inner join Vehiculo as v on v.Id_Vehiculo = r.Vehiculo_Id inner join Beneficiario as b on b.Id_Beneficiario = r.Beneficiario_Id inner join CuentaPerfil as cb on cb.id_cuenta = b.Id_Beneficiario inner join Cajones as c on c.Id_Cajon = b.Cajon_Id inner join Zonas as z on z.Id_Zona = c.Zona_Id
where r.FechaHora_Salida is null
order by r.FechaHora_Entrada asc;

-- Consulta 2: Busqueda de estudiantes y sus vehiculos registrados por boleta (RF-04 y RF-07)
select e.Num_Boleta, cb.nombre, cb.apellido, b.Periodo, v.Placas, v.Fabricante, v.Modelo, v.Color, z.Nombre_Zona as "Zona", c.Num_cajon as "Cajon"
from Estudiante as e inner join Beneficiario as b on b.Id_Beneficiario = e.Id_Beneficiario inner join CuentaPerfil as cb on cb.id_cuenta = b.Id_Beneficiario inner join Vehiculo as v on v.Beneficiario_Id = b.Id_Beneficiario inner join Cajones as c on c.Id_Cajon = b.Cajon_Id inner join Zonas as z on z.Id_Zona = c.Zona_Id
where cb.estado = 'Activo' and v.Estatus = 1
order by e.Num_Boleta asc;

-- Consulta 3: Busqueda de docentes y sus vehiculos asignados en zona Ingenieria (RD-01)
select d.Num_Empleado, cb.nombre, cb.apellido, v.Placas, v.Fabricante, v.Modelo, z.Nombre_Zona as "Zona", c.Num_cajon as "Cajon"
from DocenteProfesor as d inner join Beneficiario as b on b.Id_Beneficiario = d.Id_Beneficiario inner join CuentaPerfil as cb on cb.id_cuenta = b.Id_Beneficiario inner join Vehiculo as v on v.Beneficiario_Id = b.Id_Beneficiario inner join Cajones as c on c.Id_Cajon = b.Cajon_Id inner join Zonas as z on z.Id_Zona = c.Zona_Id
where z.Nombre_Zona = 'Ingenieria' and cb.estado = 'Activo'
order by d.Num_Empleado asc;

-- Consulta 4: Historial de estancias finalizadas por rango de fechas (RF-16)
select r.Id_Registro, cast(r.FechaHora_Entrada as date) as "Fecha", cb.nombre as "Beneficiario", cb.apellido, b.Tipo_Beneficiario, v.Placas, z.Nombre_Zona as "Zona", c.Num_cajon as "Cajon", r.FechaHora_Entrada, r.FechaHora_Salida, DATEDIFF(MINUTE, r.FechaHora_Entrada, r.FechaHora_Salida) as "Minutos Permanencia", cop.nombre as "Operador"
from Registros as r inner join Beneficiario as b on b.Id_Beneficiario = r.Beneficiario_Id inner join CuentaPerfil as cb on cb.id_cuenta = b.Id_Beneficiario inner join Vehiculo as v on v.Id_Vehiculo = r.Vehiculo_Id inner join Cajones as c on c.Id_Cajon = b.Cajon_Id inner join Zonas as z on z.Id_Zona = c.Zona_Id inner join Operador as o on o.Id_Operador = r.Operador_Id inner join CuentaPerfil as cop on cop.id_cuenta = o.Id_Operador
where r.FechaHora_Entrada between '2026-10-01' and '2026-10-31 23:59:59' and r.FechaHora_Salida is not null
order by r.FechaHora_Entrada asc;

-- Consulta 5: Reporte de incidencias abiertas con datos del operador que reporto (RF-11)
select i.Id_Incidencias, i.Fecha_Creacion, i.Tipo_Incidencia, i.Descripcion, v.Placas, cb.nombre as "Beneficiario", cb.telefono, cop.nombre as "Operador Reporta", o.Estacionamiento as "Zona Caseta"
from Incidencias as i inner join Registros as r on r.Id_Registro = i.Registro_Id inner join Vehiculo as v on v.Id_Vehiculo = r.Vehiculo_Id inner join Beneficiario as b on b.Id_Beneficiario = r.Beneficiario_Id inner join CuentaPerfil as cb on cb.id_cuenta = b.Id_Beneficiario inner join Operador as o on o.Id_Operador = i.Operador_Id inner join CuentaPerfil as cop on cop.id_cuenta = o.Id_Operador
where i.Estado = 1
order by i.Fecha_Creacion asc;

-- 1. Vista del mapa en tiempo real de cajones por zona (RF-06 y RF-12)
create view Vista_Mapa_Cajones as
select c.Id_Cajon, z.Nombre_Zona as "Zona", c.Num_cajon as "Numero Cajon", c.Estado, cp.nombre as "Admin Asignado"
from Cajones as c inner join Zonas as z on z.Id_Zona = c.Zona_Id inner join Administradores as a on a.Id_Admin = c.Admin_Id inner join CuentaPerfil as cp on cp.id_cuenta = a.Id_Admin;

-- 2. Vista de vehiculos actualmente dentro del plantel y alertas de exceso de tiempo (RF-05 y RF-10)
create view Vista_Estancias_Activas as
select r.Id_Registro, r.FechaHora_Entrada, DATEDIFF(MINUTE, r.FechaHora_Entrada, GETDATE()) as "Minutos Transcurridos", r.Solicitud_Salida, b.Id_Beneficiario, cb.nombre as "Beneficiario", cb.apellido, b.Tipo_Beneficiario, v.Placas, z.Nombre_Zona as "Zona", c.Num_cajon as "Cajon", cop.nombre as "Operador Ingreso"
from Registros as r inner join Beneficiario as b on b.Id_Beneficiario = r.Beneficiario_Id inner join CuentaPerfil as cb on cb.id_cuenta = b.Id_Beneficiario inner join Vehiculo as v on v.Id_Vehiculo = r.Vehiculo_Id inner join Cajones as c on c.Id_Cajon = b.Cajon_Id inner join Zonas as z on z.Id_Zona = c.Zona_Id inner join Operador as o on o.Id_Operador = r.Operador_Id inner join CuentaPerfil as cop on cop.id_cuenta = o.Id_Operador
where r.FechaHora_Salida is null;

-- 3. Vista de padron general de beneficiarios activos con cajon y vehiculos autorizados (RF-04 y RF-15)
create view Vista_Padron_Autorizados as
select b.Id_Beneficiario, cb.nombre, cb.apellido, b.Tipo_Beneficiario, b.Periodo, cb.correo, cb.telefono, v.Placas, v.Fabricante, v.Modelo, v.Color, z.Nombre_Zona as "Zona", c.Num_cajon as "Cajon"
from Beneficiario as b inner join CuentaPerfil as cb on cb.id_cuenta = b.Id_Beneficiario inner join Vehiculo as v on v.Beneficiario_Id = b.Id_Beneficiario inner join Cajones as c on c.Id_Cajon = b.Cajon_Id inner join Zonas as z on z.Id_Zona = c.Zona_Id
where cb.estado = 'Activo' and v.Estatus = 1 and c.Estado <> 'Deshabilitado';

-- 4. Vista de estadisticas de ocupacion por zona y estado del cajon (RF-14)
create view Vista_Estadisticas_Zonas as
select z.Id_Zona, z.Nombre_Zona as "Zona", z.Capacidad_Total, c.Estado, count(c.Id_Cajon) as "Cajones"
from Zonas as z inner join Cajones as c on z.Id_Zona = c.Zona_Id
group by z.Id_Zona, z.Nombre_Zona, z.Capacidad_Total, c.Estado;

-- 5. Vista de control de cuentas de empleados (Administradores y Operadores) (RF-03)
create view Vista_Cuentas_Personal as
select cp.id_cuenta, cp.Usuario, cp.nombre, cp.apellido, cp.correo, cp.telefono, cp.tipo_cuenta, cp.estado, cp.fecha_creacion
from CuentaPerfil as cp
where cp.tipo_cuenta in ('Admin', 'Operador');

-- 6. Vista de historial consolidado de estancias finalizadas (RF-16)
create view Vista_Historial_Estancias as
select r.Id_Registro, cast(r.FechaHora_Entrada as date) as "Fecha", r.FechaHora_Entrada, r.FechaHora_Salida, DATEDIFF(MINUTE, r.FechaHora_Entrada, r.FechaHora_Salida) as "Tiempo Total", cb.nombre as "Beneficiario", cb.apellido, b.Tipo_Beneficiario, v.Placas, z.Nombre_Zona as "Zona", c.Num_cajon as "Cajon", cop.nombre as "Operador"
from Registros as r inner join Beneficiario as b on b.Id_Beneficiario = r.Beneficiario_Id inner join CuentaPerfil as cb on cb.id_cuenta = b.Id_Beneficiario inner join Vehiculo as v on v.Id_Vehiculo = r.Vehiculo_Id inner join Cajones as c on c.Id_Cajon = b.Cajon_Id inner join Zonas as z on z.Id_Zona = c.Zona_Id inner join Operador as o on o.Id_Operador = r.Operador_Id inner join CuentaPerfil as cop on cop.id_cuenta = o.Id_Operador
where r.FechaHora_Salida is not null;

-- Ejemplos de consulta rapida sobre las vistas:
select * from Vista_Mapa_Cajones
where Zona = 'Pesados' and Estado = 'Libre'
order by "Numero Cajon" asc;

select * from Vista_Estancias_Activas
where "Minutos Transcurridos" >= 480; -- alerta si supera 8 horas (480 min) segun RF-10

-------------------------------------------------------------------------------------------------------------------------


SELECT r.Id_Registro, r.FechaHora_Entrada,
       z.Nombre_Zona,
       cp.nombre + ' ' + cp.apellido AS Operador,
       o.Turno
FROM Registros r
LEFT JOIN Operador o ON r.Operador_Id = o.Id_Operador
LEFT JOIN CuentaPerfil cp ON o.Id_Operador = cp.id_cuenta
LEFT JOIN Beneficiario b ON r.Beneficiario_Id = b.Id_Beneficiario
LEFT JOIN Cajones c ON b.Cajon_Id = c.Id_Cajon
LEFT JOIN Zonas z ON c.Zona_Id = z.Id_Zona
WHERE CAST(r.FechaHora_Entrada AS DATE) = '2026-12-07'
  AND z.Nombre_Zona = 'Pesados'
  AND LTRIM(RTRIM(ISNULL(cp.nombre, '') + ' ' + ISNULL(cp.apellido, ''))) = 'Luis Perez'
  AND o.Turno = 'Matutino';



  ---------------------------------------------------------------------------------------------------------------------


GO

-- 1. Asegurar que exista un Administrador de referencia
DECLARE @AdminId INT = (SELECT TOP 1 Id_Admin FROM Administradores ORDER BY Id_Admin ASC);

IF @AdminId IS NULL
BEGIN
    INSERT INTO CuentaPerfil (estado, fecha_creacion, correo, Usuario, Contrasena_Hash, telefono, nombre, apellido, tipo_cuenta)
    VALUES ('Activo', '2026-12-07', 'admin.ref@ipn.mx', 'admin_ref', 'hash_de_prueba', '5511000011', 'Admin', 'Sistema', 'Admin');

    SET @AdminId = SCOPE_IDENTITY();
    INSERT INTO Administradores (Id_Admin, Nivel_Acceso) VALUES (@AdminId, 'Total');
END

-- 2. Asegurar que exista el Operador 'Luis Perez' con Turno = 'Matutino'
DECLARE @OperadorId INT = (
    SELECT TOP 1 o.Id_Operador
    FROM Operador o
    INNER JOIN CuentaPerfil cp ON o.Id_Operador = cp.id_cuenta
    WHERE LTRIM(RTRIM(ISNULL(cp.nombre, '') + ' ' + ISNULL(cp.apellido, ''))) = 'Luis Perez'
);

IF @OperadorId IS NULL
BEGIN
    -- Buscar si existe en CuentaPerfil pero no en Operador
    SET @OperadorId = (
        SELECT TOP 1 id_cuenta
        FROM CuentaPerfil
        WHERE LTRIM(RTRIM(ISNULL(nombre, '') + ' ' + ISNULL(apellido, ''))) = 'Luis Perez'
    );

    IF @OperadorId IS NULL
    BEGIN
        INSERT INTO CuentaPerfil (estado, fecha_creacion, correo, Usuario, Contrasena_Hash, telefono, nombre, apellido, tipo_cuenta)
        VALUES ('Activo', '2026-12-07', 'lperez.op@ipn.mx', 'lperez_op', 'hash_de_prueba', '5522222222', 'Luis', 'Perez', 'Operador');

        SET @OperadorId = SCOPE_IDENTITY();
    END

    INSERT INTO Operador (Id_Operador, Estacionamiento, Turno)
    VALUES (@OperadorId, 'Pesados', 'Matutino');
END
ELSE
BEGIN
    UPDATE Operador
    SET Turno = 'Matutino'
    WHERE Id_Operador = @OperadorId AND (Turno IS NULL OR Turno <> 'Matutino');
END

-- 3. Asegurar que exista la Zona 'Pesados'
DECLARE @ZonaId INT = (SELECT TOP 1 Id_Zona FROM Zonas WHERE Nombre_Zona = 'Pesados');

IF @ZonaId IS NULL
BEGIN
    INSERT INTO Zonas (Nombre_Zona, Capacidad_Total)
    VALUES ('Pesados', 180);

    SET @ZonaId = SCOPE_IDENTITY();
END

-- 4. Buscar un Beneficiario que ya tenga cajón asignado en 'Pesados' (o crear uno nuevo)
DECLARE @BeneficiarioId INT = (
    SELECT TOP 1 b.Id_Beneficiario
    FROM Beneficiario b
    INNER JOIN Cajones c ON b.Cajon_Id = c.Id_Cajon
    WHERE c.Zona_Id = @ZonaId
);

IF @BeneficiarioId IS NULL
BEGIN
    -- Buscar o crear un cajón libre en 'Pesados'
    DECLARE @CajonId INT = (
        SELECT TOP 1 c.Id_Cajon
        FROM Cajones c
        WHERE c.Zona_Id = @ZonaId
          AND NOT EXISTS (SELECT 1 FROM Beneficiario b WHERE b.Cajon_Id = c.Id_Cajon)
    );

    IF @CajonId IS NULL
    BEGIN
        INSERT INTO Cajones (Num_cajon, Estado, Zona_Id, Admin_Id)
        VALUES (199, 'Ocupado', @ZonaId, @AdminId);

        SET @CajonId = SCOPE_IDENTITY();
    END

    INSERT INTO CuentaPerfil (estado, fecha_creacion, correo, Usuario, Contrasena_Hash, telefono, nombre, apellido, tipo_cuenta)
    VALUES ('Activo', '2026-12-07', 'dmorales.est@alumno.ipn.mx', 'dmorales26', 'hash_de_prueba', '5588990011', 'Daniel', 'Morales', 'Estudiante');

    SET @BeneficiarioId = SCOPE_IDENTITY();

    INSERT INTO Beneficiario (Id_Beneficiario, Periodo, Periodo_Inicio, Periodo_Fin, Tipo_Beneficiario, Cajon_Id)
    VALUES (@BeneficiarioId, '2026-2', '2026-08-10', '2027-01-31', 'Estudiante', @CajonId);

    INSERT INTO Estudiante (Id_Beneficiario, Num_Boleta)
    VALUES (@BeneficiarioId, '2026640999');
END

-- 5. Buscar o crear un Vehículo activo para ese Beneficiario
DECLARE @VehiculoId INT = (
    SELECT TOP 1 Id_Vehiculo
    FROM Vehiculo
    WHERE Beneficiario_Id = @BeneficiarioId AND Estatus = 1
);

IF @VehiculoId IS NULL
BEGIN
    INSERT INTO Vehiculo (Placas, Beneficiario_Id, Fabricante, Modelo, Color, Tipo, Estatus)
    VALUES ('UPK1207', @BeneficiarioId, 'Nissan', 'Sentra', 'Blanco', 'Sedan', 1);

    SET @VehiculoId = SCOPE_IDENTITY();
END

-- 6. Insertar el Registro del '2026-12-07' si aún no existe uno con esos criterios
IF NOT EXISTS (
    SELECT 1
    FROM Registros r
    WHERE CAST(r.FechaHora_Entrada AS DATE) = '2026-12-07'
      AND r.Beneficiario_Id = @BeneficiarioId
      AND r.Operador_Id = @OperadorId
)
BEGIN
    INSERT INTO Registros (FechaHora_Entrada, FechaHora_Salida, Solicitud_Salida, Beneficiario_Id, Operador_Id, Vehiculo_Id)
    VALUES ('2026-12-07 08:15:00', NULL, 0, @BeneficiarioId, @OperadorId, @VehiculoId);
END
GO

-- 7. Ejecutar tu consulta para comprobar el resultado
SELECT r.Id_Registro, r.FechaHora_Entrada,
       z.Nombre_Zona,
       cp.nombre + ' ' + cp.apellido AS Operador,
       o.Turno
FROM Registros r
LEFT JOIN Operador o ON r.Operador_Id = o.Id_Operador
LEFT JOIN CuentaPerfil cp ON o.Id_Operador = cp.id_cuenta
LEFT JOIN Beneficiario b ON r.Beneficiario_Id = b.Id_Beneficiario
LEFT JOIN Cajones c ON b.Cajon_Id = c.Id_Cajon
LEFT JOIN Zonas z ON c.Zona_Id = z.Id_Zona
WHERE CAST(r.FechaHora_Entrada AS DATE) = '2026-12-07'
  AND z.Nombre_Zona = 'Pesados'
  AND LTRIM(RTRIM(ISNULL(cp.nombre, '') + ' ' + ISNULL(cp.apellido, ''))) = 'Luis Perez'
  AND o.Turno = 'Matutino';