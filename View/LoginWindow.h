#pragma once
#include <QWidget>
#include <QPixmap>
class QLabel;
class QLineEdit;
class QPushButton;

// Inicio de sesión (solo Administrador y Operador). Todos los mensajes son avisos DENTRO de esta pantalla.
class LoginWindow : public QWidget {
    Q_OBJECT
public:
    explicit LoginWindow(QWidget* parent = nullptr);

    // tipo: "validacion" (amarillo) | "info" (gris azulado)
    void mostrarAviso(const QString& texto, const QString& tipo = "validacion");
    void limpiarAviso();
    void bloquear(const QString& texto);   // deshabilita campos y botón (cuenta bloqueada)
    void desbloquear();
    void limpiarCampos();

signals:
    void loginRequested(const QString& usuario, const QString& contrasena);
    void solicitarSalidaRequested(const QString& identificador);

protected:
    void paintEvent(QPaintEvent* evento) override;
    QPixmap fondo;
    
private:
    void intentar();
    QLineEdit* txtUsuario;
    QLineEdit* txtContrasena;
    QPushButton* btnMostrar;
    QPushButton* btnIniciar;
    QLabel* lblAviso;
};
