#pragma once
#include <QVector>
#include <QWidget>
#include "ViewTypes.h"
class QHBoxLayout;
class QPushButton;

class VehiculosPage : public QWidget {
    Q_OBJECT
public:
    static constexpr int kMaxVehiculos = 3;
    explicit VehiculosPage(QWidget* parent = nullptr);
    void setVehiculos(const QVector<VehiculoView>& vehiculos);

signals:
    void agregarRequested();
    void editarRequested(const VehiculoView& vehiculo);
    void eliminarRequested(int idVehiculo);

private:
    QWidget* crearTarjeta(int numero, const VehiculoView& v);

    QHBoxLayout* layoutTarjetas;
    QPushButton* btnAgregar;
};
