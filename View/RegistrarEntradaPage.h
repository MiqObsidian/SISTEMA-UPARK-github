#pragma once
#include <QWidget>
#include "ViewTypes.h"
class QButtonGroup;
class QComboBox;
class QFrame;
class QLabel;
class QLineEdit;
class QPushButton;
class QVBoxLayout;

// Operador · Registrar entrada. Valida identidad → autorización → vehículo → cajón → confirmación.
// La pantalla "Entrada bloqueada" queda fuera de esta etapa.
class RegistrarEntradaPage : public QWidget {
    Q_OBJECT
public:
    explicit RegistrarEntradaPage(QWidget* parent = nullptr);

    void mostrarBeneficiario(const BeneficiarioInfo& info);     // resultado de consultarRequested
    void mostrarNoEncontrado(const QString& mensaje);
    void setZonas(const QStringList& zonas);
    void setCajonesDisponibles(const QStringList& cajones);       // de la zona elegida
    void setDisponibilidad(bool disponible, const QString& texto);
    // Muestra la notificación "Entrada registrada" dentro de esta pantalla.
    void mostrarEntradaRegistrada(const ComprobanteMovimiento& c);
    void limpiar();

signals:
    void consultarRequested(const QString& identificador);
    void zonaCambiada(const QString& zona);
    void confirmarRequested(const EntradaForm& datos);
    void irDashboardRequested();

private:
    void actualizarResumen();
    QFrame* tarjeta(const QString& titulo, QVBoxLayout*& contenido);
    QLabel* filaDato(QVBoxLayout* v, const QString& nombre);

    QLineEdit* txtIdentificador;
    QLabel* lblEstadoConsulta;
    QLabel *lblNombre, *lblTipo, *lblIdentificador, *lblDetalleAut;
    QLabel* lblAutorizacion;
    QVBoxLayout* listaVehiculos;
    QButtonGroup* grupoVehiculos;
    QComboBox *cmbZona, *cmbCajon;
    QLabel *lblDisponible, *lblSinEstancia;
    QLabel *lblResBenef, *lblResVehiculo, *lblResUbicacion, *lblValidaciones;
    QPushButton* btnConfirmar;
    QLabel *lblPaso;
    BeneficiarioInfo actual;
    bool entradaDisponible = false;
};
