#pragma once
#include <QWidget>
#include "ViewTypes.h"
class QLabel;
class QLineEdit;

class RegistroVehiculoPage : public QWidget {
    Q_OBJECT
public:
    explicit RegistroVehiculoPage(QWidget* parent = nullptr);
    void setIdentificador(const QString& identificador);
    void limpiar();
    void mostrarError(const QString& texto);

signals:
    void registrarRequested(const RegistroVehiculoForm& datos);

private:
    void validarYEnviar();

    QLineEdit* txtIdentificador;
    QLineEdit* txtPlaca;
    QLineEdit* txtMarca;
    QLineEdit* txtModelo;
    QLabel* lblError;
};
