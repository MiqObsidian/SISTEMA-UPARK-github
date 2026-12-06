#include "DashboardPage.h"
#include "UiUtils.h"

namespace {
QLabel* tarjetaGrande(QHBoxLayout* fila, const QString& titulo, const char* tono) {
    auto* f = new QFrame;
    f->setObjectName("tarjetaDato");
    f->setProperty("tono", tono);
    auto* v = new QVBoxLayout(f);
    v->setContentsMargins(16, 14, 16, 14);
    v->setSpacing(6);
    v->addWidget(ui::label(titulo, "lblDatoTitulo"));
    auto* n = ui::label("0", "lblDatoValor");
    v->addWidget(n);
    fila->addWidget(f, 1);
    return n;
}
QLabel* tarjetaChica(QHBoxLayout* fila, const QString& titulo) {
    auto* f = new QFrame;
    f->setObjectName("tarjetaDato");
    auto* h = new QHBoxLayout(f);
    h->setContentsMargins(12, 12, 12, 12);
    h->setSpacing(12);
    auto* n = ui::label("0", "lblDatoValorChico");
    h->addWidget(n);
    h->addWidget(ui::label(titulo, "lblDatoTitulo"), 1);
    fila->addWidget(f, 1);
    return n;
}
}  // namespace

DashboardPage::DashboardPage(QWidget* parent) : QWidget(parent) {
    auto* raiz = new QVBoxLayout(this);
    raiz->setContentsMargins(0, 0, 0, 0);
    auto* tarjeta = new QFrame;
    tarjeta->setObjectName("tarjetaBlanca");
    raiz->addWidget(tarjeta);
    auto* v = new QVBoxLayout(tarjeta);
    v->setContentsMargins(32, 28, 32, 28);
    v->setSpacing(18);
    v->addWidget(ui::encabezadoPagina("Dashboard", "Resumen de la operación y tareas pendientes."));

    auto* f1 = new QHBoxLayout;
    f1->setSpacing(12);
    lblDentro = tarjetaGrande(f1, "Vehículos dentro", "neutro");
    lblEntradas = tarjetaGrande(f1, "Entradas hoy", "neutro");
    lblSalidas = tarjetaGrande(f1, "Salidas hoy", "neutro");
    lblDisponibles = tarjetaGrande(f1, "Cajones disponibles", "verde");
    v->addLayout(f1);

    auto* f2 = new QHBoxLayout;
    f2->setSpacing(12);
    lblOcupados = tarjetaChica(f2, "Cajones ocupados");
    lblSolicitudes = tarjetaChica(f2, "Solicitudes pendientes");
    lblIncidencias = tarjetaChica(f2, "Incidencias activas");
    v->addLayout(f2);

    auto* acciones = new QHBoxLayout;
    acciones->setSpacing(10);
    const QVector<QPair<QString, QString>> botones = {{"Registrar entrada", "entrada"}, {"Registrar salida", "salida"},
                                                      {"Consultar mapa", "mapa"}, {"Consultar vehículos dentro", "dentro"}};
    for (int i = 0; i < botones.size(); ++i) {
        auto* b = ui::button(botones[i].first, "btnAccionRapida", i == 0 ? "primario" : "chip");
        connect(b, &QPushButton::clicked, this, [this, k = botones[i].second] { emit accionRequested(k); });
        acciones->addWidget(b);
    }
    acciones->addStretch();
    v->addLayout(acciones);

    v->addWidget(ui::label("Últimos movimientos", "lblTituloSeccion"));
    tblMovimientos = new QTableWidget;
    tblMovimientos->setObjectName("tblMovimientos");
    ui::configurarTabla(tblMovimientos, {"Folio", "Placas", "Beneficiario", "Movimiento", "Hora", "Cajón"});
    tblMovimientos->setMinimumHeight(64 + 54 * 3 + 4);
    v->addWidget(tblMovimientos);
    lblVacio = ui::label("Sin movimientos registrados.", "lblVacio");
    lblVacio->setAlignment(Qt::AlignCenter);
    v->addWidget(lblVacio);
    lblActualizacion = ui::label(QString(), "lblSubtitulo");
    v->addWidget(lblActualizacion);
    v->addStretch();
}

void DashboardPage::setResumen(const DashboardResumen& r) {
    lblDentro->setText(QString::number(r.vehiculosDentro));
    lblEntradas->setText(QString::number(r.entradasHoy));
    lblSalidas->setText(QString::number(r.salidasHoy));
    lblDisponibles->setText(QString::number(r.cajonesDisponibles));
    lblOcupados->setText(QString::number(r.cajonesOcupados));
    lblSolicitudes->setText(QString::number(r.solicitudesPendientes));
    lblIncidencias->setText(QString::number(r.incidenciasActivas));
    lblActualizacion->setText(QString("Datos de operación · %1 · Última actualización %2")
                                  .arg(ui::fechaCorta(QDate::currentDate()), r.actualizacion));
}

void DashboardPage::setMovimientos(const QVector<MovimientoFila>& filas) {
    tblMovimientos->setRowCount(filas.size());
    for (int f = 0; f < filas.size(); ++f) {
        const auto& m = filas[f];
        const QStringList c = {m.folio, m.placa, m.beneficiario, QString(), m.hora, m.cajon};
        for (int i = 0; i < c.size(); ++i) tblMovimientos->setItem(f, i, new QTableWidgetItem(c[i]));
        ui::ponerInsignia(tblMovimientos, f, 3, m.movimiento, m.movimiento == "Entrada" ? "verde" : "azul");
    }
    tblMovimientos->setFixedHeight(64 + 54 * qMax(filas.size(), 1) + 2);
    lblVacio->setVisible(filas.isEmpty());
}
