#pragma once
#include <QWidget>
#include "ViewTypes.h"
class QLabel;
class QTableWidget;

// Dashboard común a Administrador y Operador. Los números llegan por setResumen(); nada fijo en la UI.
class DashboardPage : public QWidget {
    Q_OBJECT
public:
    explicit DashboardPage(QWidget* parent = nullptr);
    void setResumen(const DashboardResumen& r);
    void setMovimientos(const QVector<MovimientoFila>& filas);

signals:
    void accionRequested(const QString& clave);   // "entrada" | "salida" | "mapa" | "dentro"

private:
    QLabel *lblDentro, *lblEntradas, *lblSalidas, *lblDisponibles;
    QLabel *lblOcupados, *lblSolicitudes, *lblIncidencias, *lblActualizacion, *lblVacio;
    QTableWidget* tblMovimientos;
};
