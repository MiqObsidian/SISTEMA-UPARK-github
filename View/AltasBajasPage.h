#pragma once
#include <QWidget>
#include "ViewTypes.h"
class QComboBox;
class QLabel;
class QTableWidget;

class AltasBajasPage : public QWidget {
    Q_OBJECT
public:
    explicit AltasBajasPage(QWidget* parent = nullptr);
    void setPeriodo(const QString& periodo);
    void setNota(const QString& nota);
    void setBeneficiarios(const QVector<BeneficiarioFila>& filas);
    QString tipoSeleccionado() const;   // "Docente" o "Estudiante"

signals:
    void tipoCambiado(const QString& tipo);
    void cambiarEstadoRequested(const QString& identificador, bool activar);

private:
    void confirmarCambio(int fila);

    QLabel* lblTitulo;
    QLabel* lblNota;
    QComboBox* cmbTipo;
    QTableWidget* tblBeneficiarios;
};
