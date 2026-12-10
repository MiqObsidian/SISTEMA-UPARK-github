#include "Overlay.h"
#include "UiUtils.h"

#include <QFrame>
#include <QGridLayout>
#include <QKeyEvent>

ModalOverlay::ModalOverlay(QWidget* parent) : QWidget(parent) {
    setObjectName("modalFondo");
    setAttribute(Qt::WA_StyledBackground, true);
    auto* centro = new QGridLayout(this);
    centro->setContentsMargins(24, 24, 24, 24);
    tarjeta = new QFrame;
    tarjeta->setObjectName("modalTarjeta");
    tarjeta->setMinimumWidth(420);
    tarjeta->setMaximumWidth(560);
    capa = new QVBoxLayout(tarjeta);
    capa->setContentsMargins(22, 20, 22, 20);
    capa->setSpacing(12);
    centro->addWidget(tarjeta, 0, 0, Qt::AlignCenter);
    hide();
}

void ModalOverlay::limpiar() {
    while (auto* it = capa->takeAt(0)) {
        if (auto* w = it->widget()) { w->hide(); w->deleteLater(); }
        else if (auto* l = it->layout()) {
            while (auto* sub = l->takeAt(0)) { if (auto* w = sub->widget()) { w->hide(); w->deleteLater(); } delete sub; }
        }
        delete it;
    }
}

void ModalOverlay::mostrar(const ModalSpec& s) {
    limpiar();
    auto* cab = new QHBoxLayout;
    auto* col = new QVBoxLayout;
    col->setSpacing(2);
    auto* et = ui::label(s.etiqueta, "modalEtiqueta");
    et->setProperty("tono", s.tono);
    col->addWidget(et);
    col->addWidget(ui::label(s.titulo, "modalTitulo"));
    auto* x = ui::button("✕", "modalCerrar");
    cab->addLayout(col, 1);
    cab->addWidget(x, 0, Qt::AlignTop);
    capa->addLayout(cab);
    connect(x, &QPushButton::clicked, this, [this] { hide(); emit elegido(-1); });

    if (!s.texto.isEmpty()) {
        auto* t = ui::label(s.texto, "lblSubtitulo");
        t->setWordWrap(true);
        capa->addWidget(t);
    }
    if (!s.filas.isEmpty()) {
        auto* caja = new QFrame;
        caja->setObjectName("modalDatos");
        caja->setProperty("tono", s.tono);
        auto* g = new QGridLayout(caja);
        g->setContentsMargins(14, 10, 14, 10);
        g->setVerticalSpacing(8);
        for (int i = 0; i < s.filas.size(); ++i) {
            g->addWidget(ui::label(s.filas[i].nombre, "lblDetalleNombre"), i, 0);
            auto* v = ui::label(s.filas[i].valor, "lblDetalleValor");
            v->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
            g->addWidget(v, i, 1);
        }
        capa->addWidget(caja);
    }
    if (!s.nota.isEmpty()) {
        auto* n = ui::label(s.nota, "modalNota");
        n->setProperty("tono", s.tonoNota);
        n->setWordWrap(true);
        capa->addWidget(n);
    }
    auto* fila = new QHBoxLayout;
    fila->addStretch();
    for (int i = 0; i < s.botones.size(); ++i) {
        auto* b = ui::button(s.botones[i].texto, "modalBoton", s.botones[i].variante.toLatin1().constData());
        fila->addWidget(b);
        connect(b, &QPushButton::clicked, this, [this, i] { hide(); emit elegido(i); });
    }
    capa->addLayout(fila);
    setGeometry(parentWidget()->rect());
    raise();
    show();
}
