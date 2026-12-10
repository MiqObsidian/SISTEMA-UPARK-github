#pragma once
#include <QMainWindow>
#include <functional>
#include "Overlay.h"
class QButtonGroup;
class QFrame;
class QLabel;
class QStackedWidget;
class QVBoxLayout;

// Ventana común: barra superior + menú lateral colapsable + páginas.
class BaseWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit BaseWindow(QWidget* parent = nullptr);
    void setNombreUsuario(const QString& nombre);
    void mostrarPagina(int indice);
    // Aviso temporal dentro de la ventana (tipo: "exito" | "error" | "info").
    void mostrarMensaje(const QString& texto, bool esError = false);
    void mostrarAviso(const QString& texto, const QString& tipo);
    // Ventana modal dentro de la ventana actual. alElegir recibe el índice del botón (-1 = cerrar).
    void mostrarModal(const ModalSpec& spec, std::function<void(int)> alElegir = nullptr);
    // Ventana BaseWindow que contiene a un widget (nullptr si no está en una).
    static BaseWindow* de(QWidget* w);
    int cantidadPaginas() const;

signals:
    void cerrarSesionRequested();
    void paginaCambiada(int indice);

protected:
    bool eventFilter(QObject* o, QEvent* e) override;
    int agregarPagina(const QString& titulo, const QString& icono, QWidget* pagina);

private:
    void alternarMenu();

    QLabel* lblUsuario;
    QFrame* panelLateral;
    QVBoxLayout* layoutMenu;
    QButtonGroup* grupoMenu;
    QStackedWidget* stackPaginas;
    void reposicionarToast();
    QLabel* toast = nullptr;
    class QTimer* temporizadorToast = nullptr;
    ModalOverlay* modal = nullptr;
    std::function<void(int)> callbackModal;
    QWidget* centralWidget_ = nullptr;
    bool menuColapsado = false;
};
