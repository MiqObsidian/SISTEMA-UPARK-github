#pragma once
#include <QWidget>
#include "ViewTypes.h"
class QComboBox;
class QDateTimeEdit;
class QLabel;
class QLineEdit;
class QTableWidget;

// Operador · Incidencias. Los tipos y estados llegan como datos (no se inventan en la UI).
class IncidenciasPage : public QWidget {
    Q_OBJECT
public:
    explicit IncidenciasPage(QWidget* parent = nullptr);
    void setTipos(const QStringList& tipos);
    void setEstados(const QStringList& estados);
    void setIncidencias(const QVector<IncidenciaFila>& filas, int total);
    void setResumen(int activas, int enAtencion, int resueltasHoy);
    void limpiarFormulario();

signals:
    void registrarRequested(const IncidenciaForm& datos);
    void filtroCambiado(const QString& estado);   // vacío = todos

private:
    QComboBox *cmbTipo, *cmbEstado, *cmbFiltroEstado;
    QLineEdit *txtBeneficiario, *txtVehiculo, *txtDescripcion;
    QDateTimeEdit* dtFecha;
    QLabel *chipActivas, *chipAtencion, *chipResueltas, *lblError, *lblPie, *lblVacio;
    QTableWidget* tabla;
};
