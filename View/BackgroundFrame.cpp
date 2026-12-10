#include "BackgroundFrame.h"

#include <QPainter>
#include <QPainterPath>

BackgroundFrame::BackgroundFrame(const QString& ruta, QWidget* parent)
    : QFrame(parent), imagen(ruta) {}

void BackgroundFrame::paintEvent(QPaintEvent*) {
    QPainter p(this);
    p.setRenderHints(QPainter::Antialiasing | QPainter::SmoothPixmapTransform);
    QPainterPath path;
    path.addRoundedRect(QRectF(rect()).adjusted(0.5, 0.5, -0.5, -0.5), 30, 30);
    p.setClipPath(path);
    p.fillRect(rect(), QColor("#4A5A45"));   // respaldo si falta la imagen
    if (!imagen.isNull()) {
        const QPixmap s = imagen.scaled(size(), Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation);
        p.drawPixmap((width() - s.width()) / 2, (height() - s.height()) / 2, s);
    }
    p.setPen(Qt::black);
    p.drawPath(path);
}
