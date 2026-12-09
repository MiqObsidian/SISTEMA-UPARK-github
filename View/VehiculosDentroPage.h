#pragma once
#include <QWidget>
#include "ViewTypes.h"
class QComboBox;
class QDateEdit;
class QLabel;
class QLineEdit;
class QPushButton;
class QTableWidget;

// Operador · Vehículos dentro (solo consulta).
class VehiculosDentroPage : public QWidget {
    Q_OBJECT
public:
    explicit VehiculosDentroPage(QWidget* parent = nullptr);
    void setZonas(const QStringList& zonas);
    void setEstancias(const QVector<EstanciaFila>& filas, int total, int desde,
                      int totalActivas = -1);   // desde: posición 1-based de la primera
    void setPagina(int pagina, int paginas);
    FiltrosEstancias filtros() const;

signals:
    void buscarRequested(const FiltrosEstancias& filtros);
    void limpiarFiltrosRequested();
    void paginaSolicitada(int delta);   // -1 anterior, +1 siguiente

private:
    QLabel *lblTotal, *lblDistribucion, *lblMostrando, *lblPagina, *lblVacio;
    QLineEdit *txtPlaca, *txtFolio;
    QComboBox* cmbZona;
    QDateEdit* dateFecha;
    QTableWidget* tabla;
    QPushButton *btnAnterior, *btnSiguiente;
};
