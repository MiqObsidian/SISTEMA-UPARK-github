#pragma once
#include <QAbstractItemView>
#include <QDateTime>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLocale>
#include <QTimer>
#include <QVBoxLayout>
#include <QIcon>
#include <QLabel>
#include <QPushButton>
#include <QStyle>
#include <QTableWidget>

namespace ui {

inline QLabel* label(const QString& texto, const char* nombre, QWidget* padre = nullptr) {
    auto* l = new QLabel(texto, padre);
    l->setObjectName(nombre);
    return l;
}

inline QPushButton* button(const QString& texto, const char* nombre, const char* variante = nullptr) {
    auto* b = new QPushButton(texto);
    b->setObjectName(nombre);
    if (variante) b->setProperty("variante", variante);
    b->setCursor(Qt::PointingHandCursor);
    return b;
}

// Vuelve a aplicar el QSS después de cambiar una propiedad dinámica.
inline void repolish(QWidget* w) {
    w->style()->unpolish(w);
    w->style()->polish(w);
}

inline void configurarTabla(QTableWidget* t, const QStringList& columnas) {
    t->setColumnCount(columnas.size());
    t->setHorizontalHeaderLabels(columnas);
    t->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    t->horizontalHeader()->setDefaultAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    t->horizontalHeader()->setFixedHeight(64);
    t->verticalHeader()->hide();
    t->verticalHeader()->setDefaultSectionSize(54);
    t->setShowGrid(false);
    t->setEditTriggers(QAbstractItemView::NoEditTriggers);
    t->setSelectionBehavior(QAbstractItemView::SelectRows);
    t->setSelectionMode(QAbstractItemView::SingleSelection);
    t->setAlternatingRowColors(true);           // filas cebra (Figma)
    t->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    t->setFocusPolicy(Qt::NoFocus);
}

// Etiqueta de estado (Dentro, Entrada, Activa…) dentro de una celda de tabla.
inline void ponerInsignia(QTableWidget* t, int fila, int col, const QString& texto, const char* tono) {
    auto* cont = new QWidget;
    auto* h = new QHBoxLayout(cont);
    h->setContentsMargins(16, 0, 0, 0);
    auto* b = label(texto, "insignia");
    b->setProperty("tono", tono);
    h->addWidget(b, 0, Qt::AlignLeft | Qt::AlignVCenter);
    h->addStretch();
    t->setCellWidget(fila, col, cont);
}

// Fecha corta en español: "06 dic 2026".
inline QString fechaCorta(const QDate& d) {
    static const char* m[] = {"ene", "feb", "mar", "abr", "may", "jun", "jul", "ago", "sep", "oct", "nov", "dic"};
    return QString("%1 %2 %3").arg(d.day(), 2, 10, QChar('0')).arg(m[d.month() - 1]).arg(d.year());
}

// Encabezado de página: título, subtítulo y fecha/hora a la derecha (reloj del sistema).
inline QWidget* encabezadoPagina(const QString& titulo, const QString& subtitulo, QLabel** lblTurno = nullptr) {
    auto* w = new QWidget;
    auto* h = new QHBoxLayout(w);
    h->setContentsMargins(0, 0, 0, 0);
    auto* izq = new QVBoxLayout;
    izq->setSpacing(4);
    izq->addWidget(label(titulo, "lblTituloPagina"));
    izq->addWidget(label(subtitulo, "lblSubtitulo"));
    auto* der = new QVBoxLayout;
    der->setSpacing(2);
    auto* fecha = label(QString(), "lblFechaHora");
    auto* hora = label(QString(), "lblSubtitulo");
    hora->setAlignment(Qt::AlignRight);
    fecha->setAlignment(Qt::AlignRight);
    der->addWidget(fecha);
    der->addWidget(hora);
    der->addStretch();
    h->addLayout(izq, 1);
    h->addLayout(der);
    auto* turno = new QLabel(w);
    turno->hide();
    if (lblTurno) *lblTurno = turno;
    auto actualizar = [fecha, hora, turno] {
        const auto ahora = QDateTime::currentDateTime();
        fecha->setText(fechaCorta(ahora.date()));
        QString t = ahora.toString("HH:mm") + " h";
        if (!turno->text().isEmpty()) t += " · " + turno->text();
        hora->setText(t);
    };
    actualizar();
    auto* reloj = new QTimer(w);
    QObject::connect(reloj, &QTimer::timeout, w, actualizar);
    QObject::connect(turno, &QLabel::linkActivated, w, actualizar);
    reloj->start(30000);
    return w;
}

}  // namespace ui
