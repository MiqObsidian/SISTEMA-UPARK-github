SET XACT_ABORT ON;

BEGIN TRY
    BEGIN TRANSACTION;

    IF COL_LENGTH('dbo.Cajones', 'Seccion') IS NOT NULL
       OR COL_LENGTH('dbo.Cajones', 'Fila') IS NOT NULL
        THROW 50010, 'La migración de distribución ya fue aplicada o quedó parcial; revisa Cajones antes de continuar.', 1;

    IF EXISTS (
        SELECT 1
        FROM dbo.Cajones
        GROUP BY Zona_Id
        HAVING COUNT(*) > 1196
    )
        THROW 50011, 'Una zona supera 26 secciones de 46 cajones; ajusta la migración antes de ejecutarla.', 1;

    ALTER TABLE dbo.Cajones
        ADD Seccion varchar(10) NOT NULL
            CONSTRAINT DF_Cajones_Seccion DEFAULT ('A'),
            Fila int NOT NULL
            CONSTRAINT DF_Cajones_Fila DEFAULT (1);

    EXEC sys.sp_executesql N'
        ALTER TABLE dbo.Cajones
            ADD CONSTRAINT CK_Cajones_Fila CHECK (Fila > 0),
                CONSTRAINT CK_Cajones_Seccion
                    CHECK (LEN(LTRIM(RTRIM(Seccion))) BETWEEN 1 AND 10);
    ';

    EXEC sys.sp_executesql N'
        ;WITH Numeracion AS (
            SELECT Id_Cajon,
                   ROW_NUMBER() OVER (PARTITION BY Zona_Id ORDER BY Num_cajon, Id_Cajon) - 1 AS indice
            FROM dbo.Cajones
        ),
        Posiciones AS (
            SELECT Id_Cajon,
                   CASE
                       WHEN indice / 46 < 26 THEN CHAR(65 + indice / 46)
                       ELSE CONCAT(
                           CHAR(65 + ((indice / 46 - 26) / 26)),
                           CHAR(65 + ((indice / 46 - 26) % 26))
                       )
                   END AS Seccion,
                   ((indice % 46) / 23) + 1 AS Fila
            FROM Numeracion
        )
        UPDATE c
        SET c.Seccion = p.Seccion,
            c.Fila = p.Fila
        FROM dbo.Cajones AS c
        INNER JOIN Posiciones AS p ON p.Id_Cajon = c.Id_Cajon;
    ';

    COMMIT TRANSACTION;
END TRY
BEGIN CATCH
    IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
    THROW;
END CATCH;
