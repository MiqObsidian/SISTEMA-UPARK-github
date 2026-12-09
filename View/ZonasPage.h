#pragma once
#include <QWidget>
#include <QStringList>
#include "ViewTypes.h"
class QButtonGroup;
class QHBoxLayout;
class QLabel;
class QPushButton;
class QScrollArea;
class QShowEvent;

// Mapa de cajones. La capacidad y la distribución llegan como datos: nada fijo en la UI.
class ZonasPage : public QWidget {
    Q_OBJECT
public:
    explicit ZonasPage(QWidget* parent = nullptr);
    void setZonas(const QStringList& zonas);
    void setCajones(const QString& zona, const QVector<CajonView>& cajones);
    void setCapacidadZona(const QString& zona, int capacidad);
    QString zonaSeleccionada() const;
    void setModoLectura(bool soloLectura);   // oculta edición (perfil Operador)

signals:
    void zonaCambiada(const QString& zona);
    void editarEstadoRequested(int idCajon);
    void agregarCajonRequested(const QString& zona);
    void editarDistribucionRequested(int idCajon);
    void actualizarMapaRequested();

private:
    void dibujarMapa();
    void seleccionar(int indice);
    void cambiarZoom(int paso);
    void showEvent(QShowEvent* event) override;

    QVector<CajonView> cajones;
    QString zonaMostrada;
    int zoom = 100;
    int seleccionado = -1;

    QButtonGroup* grupoZonas;
    QHBoxLayout* selectorZonas;
    QButtonGroup* grupoCajones;
    QScrollArea* areaMapa;
    QLabel* lblTotal;
    QLabel* lblDisponibles;
    QLabel* lblOcupados;
    QLabel* lblReservados;
    QLabel* lblDescripcion;
    QLabel* lblZoom;
    QLabel* lblNumero;
    QLabel* lblZona;
    QLabel* lblEstado;
    QLabel* lblBeneficiario;
    QLabel* lblVehiculosRegistrados;
    QLabel* lblTipo;
    QLabel* lblVehiculo;
    QLabel* lblPlaca;
    QPushButton* btnEditarEstado;
    QWidget* barraAcciones = nullptr;
};
