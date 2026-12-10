#include "RegistrarSalidaPage.h"
#include "BaseWindow.h"
#include "UiUtils.h"

#include <QGridLayout>
#include <QLineEdit>

namespace {
QLabel* fila(QVBoxLayout* v, const QString& nombre) {
    auto* h = new QHBoxLayout;
    h->addWidget(ui::label(nombre, "lblDetalleNombre"));
    auto* val = ui::label("—", "lblDetalleValor");
    val->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    h->addWidget(val, 1);
    v->addLayout(h);
    return val;
}
QFrame* panel(QVBoxLayout*& v) {
    auto* f = new QFrame;
    f->setObjectName("tarjetaSeccion");
    v = new QVBoxLayout(f);
    v->setContentsMargins(20, 18, 20, 18);
    v->setSpacing(10);
    return f;
}
}  // namespace

RegistrarSalidaPage::RegistrarSalidaPage(QWidget* parent) : QWidget(parent) {
    auto* raiz = new QVBoxLayout(this);
    raiz->setContentsMargins(0, 0, 0, 0);
    auto* marco = new QFrame;
    marco->setObjectName("tarjetaBlanca");
    raiz->addWidget(marco);
    auto* v = new QVBoxLayout(marco);
    v->setContentsMargins(32, 28, 32, 28);
    v->setSpacing(14);
    v->addWidget(ui::encabezadoPagina("Registrar salida", "Localiza la estancia y verifica la salida física del vehículo."));

    QVBoxLayout* cb;
    v->addWidget(panel(cb));
    cb->addWidget(ui::label("Buscar estancia activa", "lblTituloSeccion"));
    cb->addWidget(ui::label("Placas o folio", "lblFiltro"));
    auto* hb = new QHBoxLayout;
    txtBusqueda = new QLineEdit;
    txtBusqueda->setObjectName("txtBusquedaSalida");
    auto* btnBuscar = ui::button("Buscar", "btnBuscarSalida", "primario");
    hb->addWidget(txtBusqueda, 1);
    hb->addWidget(btnBuscar);
    cb->addLayout(hb);
    lblMensajeBusqueda = ui::label(QString(), "lblEstadoConsulta");
    cb->addWidget(lblMensajeBusqueda);

    auto* g = new QGridLayout;
    g->setSpacing(14);
    QVBoxLayout* ce;
    panelEstancia = panel(ce);
    auto* hf = new QHBoxLayout;
    lblFolio = ui::label("Folio —", "lblTituloSeccion");
    lblEstado = ui::label(QString(), "insignia");
    lblEstado->setProperty("tono", "verde");
    hf->addWidget(lblFolio);
    hf->addWidget(lblEstado);
    hf->addStretch();
    ce->addLayout(hf);
    lblPlaca = ui::label("—", "lblPlacaGrande");
    ce->addWidget(lblPlaca);
    lblVehiculo = ui::label(QString(), "lblSubtitulo");
    ce->addWidget(lblVehiculo);
    lblBenef = fila(ce, "Beneficiario");
    lblIdent = fila(ce, "Identificador");
    lblZonaCajon = fila(ce, "Zona / Cajón");
    lblFecha = fila(ce, "Fecha de entrada");
    lblHora = fila(ce, "Hora de entrada");
    auto* tiempo = new QFrame;
    tiempo->setObjectName("cajaTiempo");
    auto* ht = new QHBoxLayout(tiempo);
    ht->setContentsMargins(12, 12, 12, 12);
    ht->addWidget(ui::label("Tiempo transcurrido", "lblDetalleNombre"));
    lblTiempo = ui::label("—", "lblTiempo");
    ht->addWidget(lblTiempo, 1, Qt::AlignRight);
    ce->addWidget(tiempo);
    ce->addStretch();
    g->addWidget(panelEstancia, 0, 0);

    QVBoxLayout* cv;
    panelVerifica = panel(cv);
    cv->addWidget(ui::label("Verifica antes de finalizar", "lblTituloSeccion"));
    for (const char* paso : {"1. Comprueba las placas del vehículo.", "2. Confirma que el vehículo sale físicamente.",
                             "3. Confirma la operación para liberar el cajón."})
        cv->addWidget(ui::label(paso, "lblPaso"));
    auto* aviso = new QFrame;
    aviso->setObjectName("notaAmarillaCaja");
    auto* va = new QVBoxLayout(aviso);
    va->setContentsMargins(14, 12, 14, 12);
    va->setSpacing(4);
    va->addWidget(ui::label("La salida física la confirma el operador", "lblTituloAviso"));
    auto* t = ui::label("Una solicitud del beneficiario no termina la estancia ni libera el cajón automáticamente.", "lblTextoAviso");
    t->setWordWrap(true);
    va->addWidget(t);
    cv->addWidget(aviso);
    btnConfirmar = ui::button("Confirmar salida", "btnConfirmarSalida", "primario");
    btnConfirmar->setEnabled(false);
    cv->addWidget(btnConfirmar, 0, Qt::AlignLeft);
    cv->addWidget(ui::label("Se mostrará un resumen antes de finalizar.", "lblSubtitulo"));
    cv->addStretch();
    g->addWidget(panelVerifica, 0, 1);
    g->setColumnStretch(0, 1);
    g->setColumnStretch(1, 1);
    v->addLayout(g);

    QVBoxLayout* cs;
    panelSolicitud = panel(cs);
    cs->addWidget(ui::label("Solicitud de salida relacionada", "lblTituloSeccion"));
    auto* hs = new QHBoxLayout;
    lblSolTitulo = ui::label(QString(), "lblDetalleValor");
    lblSolEstado = ui::label(QString(), "insignia");
    lblSolEstado->setProperty("tono", "ambar");
    hs->addWidget(lblSolTitulo, 1);
    hs->addWidget(lblSolEstado);
    cs->addLayout(hs);
    lblSolNota = ui::label(QString(), "lblSubtitulo");
    cs->addWidget(lblSolNota);
    v->addWidget(panelSolicitud);
    v->addStretch();

    limpiar();
    connect(btnBuscar, &QPushButton::clicked, this, [this] {
        const QString q = txtBusqueda->text().trimmed();
        if (q.isEmpty()) { mostrarNoEncontrada("Ingresa las placas o el folio."); return; }
        emit buscarRequested(q);
    });
    connect(txtBusqueda, &QLineEdit::returnPressed, btnBuscar, &QPushButton::click);
    connect(btnConfirmar, &QPushButton::clicked, this, [this] {
        auto* ventana = BaseWindow::de(this);
        if (!ventana) return;
        ModalSpec s;
        s.etiqueta = "CONFIRMACIÓN DEL OPERADOR";
        s.titulo = "¿Confirmar salida física?";
        s.texto = "Revisa la estancia antes de finalizar la operación.";
        s.filas = {{"Folio", actual.folio}, {"Beneficiario", actual.beneficiario}, {"Placas", actual.placa},
                   {"Cajón", actual.zonaCajon}, {"Entrada", actual.fechaEntrada + " · " + actual.horaEntrada},
                   {"Tiempo de permanencia", actual.transcurrido}};
        s.nota = "Confirma únicamente si el vehículo ya sale físicamente. Esta acción finalizará la estancia y liberará el cajón.";
        s.tonoNota = "aviso";
        s.botones = {{"Volver", "chip"}, {"Sí, confirmar salida", "primario"}};
        const QString folio = actual.folio;
        ventana->mostrarModal(s, [this, folio](int i) { if (i == 1) emit salidaConfirmada(folio); });
    });
}

void RegistrarSalidaPage::limpiar() {
    actual = EstanciaDetalle{};
    txtBusqueda->clear();
    lblMensajeBusqueda->clear();
    panelEstancia->setEnabled(false);
    for (auto* l : {lblBenef, lblIdent, lblZonaCajon, lblFecha, lblHora, lblTiempo}) l->setText("—");
    lblFolio->setText("Folio —");
    lblPlaca->setText("—");
    lblVehiculo->clear();
    lblEstado->hide();
    panelSolicitud->hide();
    btnConfirmar->setEnabled(false);
}

void RegistrarSalidaPage::mostrarNoEncontrada(const QString& mensaje) {
    actual = EstanciaDetalle{};
    panelEstancia->setEnabled(false);
    panelSolicitud->hide();
    lblEstado->hide();
    btnConfirmar->setEnabled(false);
    lblMensajeBusqueda->setText(mensaje);
    lblMensajeBusqueda->setProperty("tipo", "error");
    ui::repolish(lblMensajeBusqueda);
}

void RegistrarSalidaPage::mostrarEstancia(const EstanciaDetalle& e) {
    actual = e;
    lblMensajeBusqueda->clear();
    panelEstancia->setEnabled(true);
    lblFolio->setText("Folio " + e.folio);
    lblEstado->setText(e.estado);
    lblEstado->show();
    lblPlaca->setText(e.placa);
    lblVehiculo->setText(e.vehiculo);
    lblBenef->setText(e.beneficiario);
    lblIdent->setText(e.identificador);
    lblZonaCajon->setText(e.zonaCajon);
    lblFecha->setText(e.fechaEntrada);
    lblHora->setText(e.horaEntrada);
    lblTiempo->setText(e.transcurrido);
    panelSolicitud->setVisible(!e.solicitud.isEmpty());
    lblSolTitulo->setText(e.solicitud);
    lblSolEstado->setText(e.solicitudEstado);
    lblSolNota->setText(e.solicitudNota);
    btnConfirmar->setEnabled(e.estado.compare("Dentro", Qt::CaseInsensitive) == 0 &&
                             e.solicitudEstado == "Pendiente");
}

void RegistrarSalidaPage::mostrarSalidaRegistrada(const ComprobanteMovimiento& c) {
    auto* ventana = BaseWindow::de(this);
    if (!ventana) return;
    ModalSpec s;
    s.etiqueta = "✓ OPERACIÓN COMPLETADA";
    s.titulo = "Salida registrada";
    s.texto = "La estancia se finalizó mediante confirmación del operador.";
    s.tono = "exito";
    s.filas = {{"Folio", c.folio}, {"Placas", c.placa}, {"Fecha", c.fecha}, {"Hora de entrada", c.horaEntrada},
               {"Hora de salida", c.horaSalida}, {"Tiempo de permanencia", c.permanencia}};
    s.nota = QString("Cajón %1 disponible. Solicitud de salida atendida.").arg(c.cajon);
    s.tonoNota = "exito";
    s.botones = {{"Ver vehículos dentro", "chip"}, {"Registrar otra salida", "primario"}};
    ventana->mostrarModal(s, [this](int i) {
        limpiar();
        if (i == 0) emit verVehiculosDentroRequested();
    });
}
