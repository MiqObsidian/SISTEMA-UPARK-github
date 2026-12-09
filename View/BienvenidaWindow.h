#ifndef BIENVENIDAWINDOW_H
#define BIENVENIDAWINDOW_H
#pragma once
#include <QPixmap>
#include <QWidget>

class QFrame;
class QLabel;
class QPushButton;
class Acentos;

// Pantalla de bienvenida (primera pantalla): foto, mensaje y dos tarjetas "Iniciar Sesión" / "Registrarse".
// Se diseña sobre un lienzo de 1440x1024 (el de Figma) y se escala al tamaño de la ventana.
class BienvenidaWindow : public QWidget {
    Q_OBJECT
public:
    explicit BienvenidaWindow(QWidget* parent = nullptr);

signals:
    void iniciarSesionRequested();
    void registrarseRequested();

protected:
    void paintEvent(QPaintEvent* evento) override;
    void resizeEvent(QResizeEvent* evento) override;

private:
    void aplicarEscala();

    QPixmap fondo;
    QPixmap logoImagen;
    double escala = 1.0, ox = 0.0, oy = 0.0;

    QFrame* logoTarjeta;
    QLabel* logo;
    QLabel* lblTitulo;
    QFrame* cajaTexto;
    QLabel* lblTexto;
    QFrame* tarjetaIniciar;
    QFrame* tarjetaRegistro;
    QLabel* lblActivo;
    QLabel* lblContinuamos;
    QLabel* lblPrimeraVez;
    QLabel* lblRegistra;
    QPushButton* btnIniciar;
    QPushButton* btnRegistrar;
    Acentos* acentos;
};

#endif // BIENVENIDAWINDOW_H
