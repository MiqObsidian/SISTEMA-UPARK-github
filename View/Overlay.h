#pragma once
// Avisos y ventanas modales DENTRO de la ventana actual (no son ventanas ni pantallas nuevas).
#include <QVector>
#include <QWidget>

struct ModalFila { QString nombre, valor; };
struct ModalBoton { QString texto; QString variante; };   // variante: primario | neutro

struct ModalSpec {
    QString etiqueta;            // "✓ OPERACIÓN COMPLETADA"
    QString titulo;
    QString texto;
    QString tono = "neutro";     // exito | neutro (color del cuadro de datos)
    QVector<ModalFila> filas;
    QString nota;                // franja inferior de color
    QString tonoNota = "exito";  // exito | aviso
    QVector<ModalBoton> botones;
};

class ModalOverlay : public QWidget {
    Q_OBJECT
public:
    explicit ModalOverlay(QWidget* parent);
    void mostrar(const ModalSpec& spec);
signals:
    void elegido(int indiceBoton);   // -1 = cerrado con la X
private:
    void limpiar();
    class QFrame* tarjeta = nullptr;
    class QVBoxLayout* capa = nullptr;
};
