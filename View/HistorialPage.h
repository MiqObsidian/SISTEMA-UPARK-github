#pragma once
#include <QWidget>
#include "ViewTypes.h"
class QComboBox;
class QDateEdit;
class QLabel;
class QTableWidget;

class HistorialPage : public QWidget {
    Q_OBJECT
public:
    explicit HistorialPage(QWidget* parent = nullptr);
    void setPeriodo(const QString& periodo);
    void setOpcionesFiltros(const QStringList& zonas, const QStringList& operadores, const QStringList& turnos);
    void setRegistros(const QVector<AccesoFila>& filas);
    FiltrosHistorial filtros() const;

signals:
    void filtrosCambiados(const FiltrosHistorial& filtros);

private:
    QLabel* lblTitulo;
    QComboBox* cmbZona;
    QComboBox* cmbOperador;
    QComboBox* cmbTurno;
    QDateEdit* dateFecha;
    QTableWidget* tblAccesos;
    QLabel* lblVacio;
};
