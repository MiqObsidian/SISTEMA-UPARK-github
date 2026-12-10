#pragma once
#include <QWidget>
#include "ViewTypes.h"
class QFrame;
class QLabel;
class QLineEdit;
class QPushButton;

// Operador · Registrar salida. La salida física SOLO la confirma el operador.
class RegistrarSalidaPage : public QWidget {
    Q_OBJECT
public:
    explicit RegistrarSalidaPage(QWidget* parent = nullptr);
    void mostrarEstancia(const EstanciaDetalle& e);
    void mostrarNoEncontrada(const QString& mensaje);
    // Notificación "Salida registrada" dentro de esta pantalla.
    void mostrarSalidaRegistrada(const ComprobanteMovimiento& c);
    void limpiar();

signals:
    void buscarRequested(const QString& placasOFolio);
    void salidaConfirmada(const QString& folio);   // el operador aceptó "¿Confirmar salida física?"
    void verVehiculosDentroRequested();

private:
    QLineEdit* txtBusqueda;
    QLabel *lblFolio, *lblEstado, *lblPlaca, *lblVehiculo, *lblBenef, *lblIdent, *lblZonaCajon, *lblFecha, *lblHora, *lblTiempo;
    QLabel *lblMensajeBusqueda, *lblSolTitulo, *lblSolEstado, *lblSolNota;
    QFrame *panelEstancia, *panelSolicitud, *panelVerifica;
    QPushButton* btnConfirmar;
    EstanciaDetalle actual;
};
