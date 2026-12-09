#ifndef REGISTROBENEFICIARIOWINDOW_H
#define REGISTROBENEFICIARIOWINDOW_H
#pragma once
#include <QPixmap>
#include <QWidget>

class QComboBox;
class QFrame;
class QLabel;
class QLineEdit;
class QPushButton;
class FlechaCombo;

// Registro del beneficiario (formulario). Se diseña sobre el lienzo de 1440x1024 de Figma y se escala a la ventana.
// El rol se elige en un desplegable: "Alumno" o "Empleado de UPIICSA".
class RegistroBeneficiarioWindow : public QWidget {
    Q_OBJECT
public:
    explicit RegistroBeneficiarioWindow(QWidget* parent = nullptr);

    // Aviso DENTRO de la pantalla (no abre ventanas). Cadena vacía lo oculta.
    void mostrarAviso(const QString& texto);
    void limpiarCampos();

signals:
    // El controlador valida y guarda; la ventana solo entrega lo escrito.
    void registrarseRequested(const QString& nombre, const QString& apellido, const QString& rol,
                              const QString& boletaOEmpleado, const QString& correo, const QString& contrasena);

protected:
    void paintEvent(QPaintEvent* evento) override;
    void resizeEvent(QResizeEvent* evento) override;

private:
    void aplicarEscala();
    void intentar();

    QPixmap foto, logoImagen;
    double escala = 1.0, ox = 0.0, oy = 0.0;

    QFrame* logoTarjeta;
    QLabel* logo;
    QLabel* lblTitulo;
    QLabel* lblSubtitulo;
    QFrame* tarjetaForm;
    QLabel* lblNombre;
    QLabel* lblApellido;
    QLabel* lblRol;
    QLabel* lblIdentificador;
    QLabel* lblCorreo;
    QLabel* lblContrasena;
    QLineEdit* txtNombre;
    QLineEdit* txtApellido;
    QComboBox* cmbRol;
    QLineEdit* txtIdentificador;
    QLineEdit* txtCorreo;
    QLineEdit* txtContrasena;
    FlechaCombo* flecha;
    QLabel* lblAviso;
    QPushButton* btnRegistrar;
};
#endif // REGISTROBENEFICIARIOWINDOW_H
