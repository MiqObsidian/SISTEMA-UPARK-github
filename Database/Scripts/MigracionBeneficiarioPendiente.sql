USE Proyecto_UPark;
GO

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

ALTER TABLE dbo.Beneficiario ALTER COLUMN Periodo_Inicio DATE NULL;
ALTER TABLE dbo.Beneficiario ALTER COLUMN Periodo_Fin DATE NULL;
ALTER TABLE dbo.Beneficiario ALTER COLUMN Cajon_Id INT NULL;

IF NOT EXISTS (
    SELECT 1 FROM sys.indexes
    WHERE object_id = OBJECT_ID('dbo.Beneficiario')
      AND name = 'UX_Beneficiario_Cajon_Id_NotNull'
)
    CREATE UNIQUE INDEX UX_Beneficiario_Cajon_Id_NotNull
        ON dbo.Beneficiario(Cajon_Id)
        WHERE Cajon_Id IS NOT NULL;
GO
