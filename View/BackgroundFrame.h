#pragma once
#include <QFrame>
#include <QPixmap>

// Tarjeta con foto de fondo (modo "cover") y esquinas redondeadas.
class BackgroundFrame : public QFrame {
    Q_OBJECT
public:
    explicit BackgroundFrame(const QString& ruta, QWidget* parent = nullptr);

protected:
    void paintEvent(QPaintEvent* evento) override;

private:
    QPixmap imagen;
};
