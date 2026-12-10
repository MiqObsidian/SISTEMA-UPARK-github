#pragma once
#include <QWidget>
#include "ViewTypes.h"
class QComboBox;
class QLabel;
class QLineEdit;
class QPushButton;
class QTableWidget;

// Operador · Incidencias. Los tipos y estados llegan como datos (no se inventan en la UI).
class IncidenciasPage : public QWidget {
    Q_OBJECT
public:
    explicit IncidenciasPage(QWidget* parent = nullptr);
    void setTipos(const QStringList& tipos);
    void setEstados(const QStringList& estados);
    void setEstancias(const QVector<IncidenciaEstancia>& estancias);
    void setIncidencias(const QVector<IncidenciaFila>& filas, int total);
    void setResumen(int activas, int resueltasHoy);
    QString filtroEstado() const;
    void limpiarFormulario();

signals:
    void registrarRequested(const IncidenciaForm& datos);
    void filtroCambiado(const QString& estado);   // vacío = todos

private:
    QComboBox *cmbTipo, *cmbRegistro, *cmbFiltroEstado;
    QLineEdit* txtDescripcion;
    QPushButton* btnRegistrar;
    QLabel *chipActivas, *chipResueltas, *lblError, *lblPie, *lblVacio;
    QTableWidget* tabla;
};
