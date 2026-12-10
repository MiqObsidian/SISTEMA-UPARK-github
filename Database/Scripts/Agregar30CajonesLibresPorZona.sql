USE Proyecto_UPark;
GO

SET NOCOUNT ON;
SET XACT_ABORT ON;

BEGIN TRY
    BEGIN TRANSACTION;

    IF OBJECT_ID(N'dbo.UParkDataMigrations', N'U') IS NULL
    BEGIN
        CREATE TABLE dbo.UParkDataMigrations (
            MigrationKey varchar(100) NOT NULL PRIMARY KEY,
            AppliedAt datetime2 NOT NULL
                CONSTRAINT DF_UParkDataMigrations_AppliedAt DEFAULT SYSUTCDATETIME()
        );
    END;

    IF EXISTS (
        SELECT 1
        FROM dbo.UParkDataMigrations WITH (UPDLOCK, HOLDLOCK)
        WHERE MigrationKey = 'Agregar30CajonesLibresPorZona'
    )
    BEGIN
        COMMIT TRANSACTION;
        SELECT N'Este cambio ya fue aplicado; no se agregaron cajones adicionales.' AS Resultado;
        RETURN;
    END;

    IF COL_LENGTH(N'dbo.Cajones', N'Seccion') IS NULL
       OR COL_LENGTH(N'dbo.Cajones', N'Fila') IS NULL
        THROW 50010, 'Primero aplica la migracion de distribucion de cajones.', 1;

    IF NOT EXISTS (SELECT 1 FROM dbo.Zonas)
        THROW 50011, 'No hay zonas registradas para agregar cajones.', 1;

    IF EXISTS (SELECT 1 FROM dbo.Zonas WHERE Capacidad_Total IS NULL)
        THROW 50012, 'Todas las zonas deben tener capacidad configurada.', 1;

    IF NOT EXISTS (SELECT 1 FROM dbo.Administradores)
        THROW 50013, 'No hay administradores para asignar a los nuevos cajones.', 1;

    IF EXISTS (
        SELECT 1
        FROM dbo.Cajones
        GROUP BY Zona_Id
        HAVING COUNT(*) > 1166
    )
        THROW 50014, 'Una zona excederia el limite de 1196 posiciones soportadas.', 1;

    DECLARE @AdminId int = (SELECT MIN(Id_Admin) FROM dbo.Administradores);
    DECLARE @Offsets TABLE (Numero int NOT NULL PRIMARY KEY);
    INSERT INTO @Offsets (Numero)
    VALUES (1), (2), (3), (4), (5), (6), (7), (8), (9), (10),
           (11), (12), (13), (14), (15), (16), (17), (18), (19), (20),
           (21), (22), (23), (24), (25), (26), (27), (28), (29), (30);

    ;WITH Bases AS (
        SELECT z.Id_Zona,
               COUNT(c.Id_Cajon) AS CajonesActuales,
               COALESCE(MAX(c.Num_cajon), 0) AS NumeroMaximo,
               COALESCE(MIN(c.Admin_Id), @AdminId) AS AdminId
        FROM dbo.Zonas z
        LEFT JOIN dbo.Cajones c ON c.Zona_Id = z.Id_Zona
        GROUP BY z.Id_Zona
    )
    INSERT INTO dbo.Cajones (Num_cajon, Estado, Zona_Id, Admin_Id, Seccion, Fila)
    SELECT b.NumeroMaximo + n.Numero,
           'Libre',
           b.Id_Zona,
           b.AdminId,
           CHAR(65 + ((b.CajonesActuales + n.Numero - 1) / 46)),
           (((b.CajonesActuales + n.Numero - 1) % 46) / 23) + 1
    FROM Bases b
    CROSS JOIN @Offsets n;

    UPDATE dbo.Zonas
    SET Capacidad_Total = Capacidad_Total + 30;

    INSERT INTO dbo.UParkDataMigrations (MigrationKey)
    VALUES ('Agregar30CajonesLibresPorZona');

    COMMIT TRANSACTION;

    SELECT z.Nombre_Zona,
           z.Capacidad_Total,
           COUNT(c.Id_Cajon) AS CajonesRegistrados,
           SUM(CASE WHEN c.Estado = 'Libre' THEN 1 ELSE 0 END) AS CajonesLibres
    FROM dbo.Zonas z
    LEFT JOIN dbo.Cajones c ON c.Zona_Id = z.Id_Zona
    GROUP BY z.Id_Zona, z.Nombre_Zona, z.Capacidad_Total
    ORDER BY z.Nombre_Zona, z.Id_Zona;
END TRY
BEGIN CATCH
    IF @@TRANCOUNT > 0
        ROLLBACK TRANSACTION;
    THROW;
END CATCH;
