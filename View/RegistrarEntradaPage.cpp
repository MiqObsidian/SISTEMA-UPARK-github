#include "RegistrarEntradaPage.h"
#include "BaseWindow.h"
#include "UiUtils.h"

#include <QButtonGroup>
#include <QComboBox>
#include <QGridLayout>
#include <QLineEdit>
#include <QRadioButton>
#include <QSignalBlocker>

QFrame* RegistrarEntradaPage::tarjeta(const QString& titulo, QVBoxLayout*& contenido) {
    auto* f = new QFrame;
    f->setObjectName("tarjetaSeccion");
    contenido = new QVBoxLayout(f);
    contenido->setContentsMargins(20, 18, 20, 18);
    contenido->setSpacing(10);
    contenido->addWidget(ui::label(titulo, "lblTituloSeccion"));
    return f;
}

QLabel* RegistrarEntradaPage::filaDato(QVBoxLayout* v, const QString& nombre) {
    auto* h = new QHBoxLayout;
    h->addWidget(ui::label(nombre, "lblDetalleNombre"));
    auto* val = ui::label("—", "lblDetalleValor");
    val->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    h->addWidget(val, 1);
    v->addLayout(h);
    return val;
}

RegistrarEntradaPage::RegistrarEntradaPage(QWidget* parent) : QWidget(parent) {
    auto* raiz = new QVBoxLayout(this);
    raiz->setContentsMargins(0, 0, 0, 0);
    auto* marco = new QFrame;
    marco->setObjectName("tarjetaBlanca");
    raiz->addWidget(marco);
    auto* v = new QVBoxLayout(marco);
    v->setContentsMargins(32, 28, 32, 28);
    v->setSpacing(14);
    v->addWidget(ui::encabezadoPagina("Registrar entrada", "Valida al beneficiario y confirma el ingreso de su vehículo."));

    lblPaso = ui::label("→ Identidad   →  Autorización   →  Vehículo   →  Cajón   →  Confirmación", "barraPasos");
    v->addWidget(lblPaso);

    // 1. Identificar
    QVBoxLayout* c1;
    v->addWidget(tarjeta("1. Identificar beneficiario", c1));
    c1->addWidget(ui::label("Número de boleta o empleado", "lblFiltro"));
    auto* h1 = new QHBoxLayout;
    txtIdentificador = new QLineEdit;
    txtIdentificador->setObjectName("txtIdentificadorEntrada");
    txtIdentificador->setMaxLength(20);
    auto* btnConsultar = ui::button("Consultar", "btnConsultar", "primario");
    h1->addWidget(txtIdentificador, 1);
    h1->addWidget(btnConsultar);
    c1->addLayout(h1);
    lblEstadoConsulta = ui::label(QString(), "lblEstadoConsulta");
    lblEstadoConsulta->setMinimumHeight(20);
    c1->addWidget(lblEstadoConsulta);

    auto* fila2 = new QGridLayout;
    fila2->setSpacing(14);
    // 2. Información
    QVBoxLayout* c2;
    fila2->addWidget(tarjeta("2. Información del beneficiario", c2), 0, 0);
    lblNombre = filaDato(c2, "Nombre");
    lblTipo = filaDato(c2, "Tipo de beneficiario");
    lblIdentificador = filaDato(c2, "Identificador institucional");
    auto* ha = new QHBoxLayout;
    ha->addWidget(ui::label("Estado de autorización", "lblDetalleNombre"));
    lblAutorizacion = ui::label("—", "insignia");
    lblAutorizacion->setProperty("tono", "gris");
    ha->addWidget(lblAutorizacion, 0, Qt::AlignRight);
    c2->addLayout(ha);
    lblDetalleAut = ui::label(QString(), "lblSubtitulo");
    c2->addWidget(lblDetalleAut);
    c2->addStretch();

    // 3. Vehículo
    QVBoxLayout* c3;
    fila2->addWidget(tarjeta("3. Seleccionar vehículo", c3), 0, 1);
    listaVehiculos = new QVBoxLayout;
    listaVehiculos->setSpacing(8);
    c3->addLayout(listaVehiculos);
    c3->addStretch();
    grupoVehiculos = new QButtonGroup(this);

    // 4. Estacionamiento
    QVBoxLayout* c4;
    fila2->addWidget(tarjeta("4. Información del estacionamiento", c4), 1, 0);
    auto* g = new QGridLayout;
    g->setHorizontalSpacing(12);
    cmbZona = new QComboBox;
    cmbCajon = new QComboBox;
    cmbZona->setObjectName("cmbZonaEntrada");
    cmbCajon->setObjectName("cmbCajonEntrada");
    for (auto* c : {cmbZona, cmbCajon}) c->setProperty("campo", true);
    g->addWidget(ui::label("Zona", "lblFiltro"), 0, 0);
    g->addWidget(ui::label("Cajón asignado", "lblFiltro"), 0, 1);
    g->addWidget(cmbZona, 1, 0);
    g->addWidget(cmbCajon, 1, 1);
    c4->addLayout(g);
    auto* hd = new QHBoxLayout;
    hd->addWidget(ui::label("Disponibilidad", "lblDetalleNombre"));
    lblDisponible = ui::label("—", "lblDetalleValor");
    hd->addWidget(lblDisponible, 1, Qt::AlignRight);
    c4->addLayout(hd);
    lblSinEstancia = ui::label(QString(), "insignia");
    lblSinEstancia->setProperty("tono", "verde");
    lblSinEstancia->hide();
    c4->addWidget(lblSinEstancia, 0, Qt::AlignLeft);
    c4->addWidget(ui::label("La disponibilidad se verifica de nuevo al confirmar.", "lblSubtitulo"));
    c4->addStretch();

    // 5. Confirmar
    QVBoxLayout* c5;
    fila2->addWidget(tarjeta("5. Confirmar entrada", c5), 1, 1);
    lblResBenef = filaDato(c5, "Beneficiario");
    lblResVehiculo = filaDato(c5, "Vehículo");
    lblResUbicacion = filaDato(c5, "Ubicación");
    auto* hb = new QHBoxLayout;
    auto* btnCancelar = ui::button("Cancelar", "btnCancelarEntrada", "neutro");
    btnConfirmar = ui::button("Confirmar entrada", "btnConfirmarEntrada", "primario");
    btnConfirmar->setEnabled(false);
    hb->addWidget(btnCancelar);
    hb->addWidget(btnConfirmar);
    hb->addStretch();
    c5->addLayout(hb);
    lblValidaciones = ui::label("Solo se habilita con las 4 validaciones correctas.", "lblEstadoConsulta");
    c5->addWidget(lblValidaciones);
    c5->addStretch();
    fila2->setColumnStretch(0, 1);
    fila2->setColumnStretch(1, 1);
    v->addLayout(fila2);

    v->addWidget(ui::label("Una sola estancia activa por beneficiario. Si una validación falla, la entrada permanece bloqueada.",
                           "notaAmarilla"));
    v->addStretch();

    connect(btnConsultar, &QPushButton::clicked, this, [this] {
        const QString id = txtIdentificador->text().trimmed();
        if (id.isEmpty()) {
            lblEstadoConsulta->setText("Ingresa una boleta o número de empleado.");
            lblEstadoConsulta->setProperty("tipo", "error");
            ui::repolish(lblEstadoConsulta);
            return;
        }
        emit consultarRequested(id);
    });
    connect(txtIdentificador, &QLineEdit::returnPressed, btnConsultar, &QPushButton::click);
    connect(btnCancelar, &QPushButton::clicked, this, &RegistrarEntradaPage::limpiar);
    connect(cmbZona, &QComboBox::activated, this, [this] { emit zonaCambiada(cmbZona->currentText()); });
    connect(cmbCajon, &QComboBox::currentIndexChanged, this, [this] { actualizarResumen(); });
    connect(grupoVehiculos, &QButtonGroup::idClicked, this, [this] { actualizarResumen(); });
    connect(btnConfirmar, &QPushButton::clicked, this, [this] {
        EntradaForm f;
        f.identificador = actual.identificador;
        f.idVehiculo = grupoVehiculos->checkedId();
        f.zona = cmbZona->currentText();
        f.cajon = cmbCajon->currentText();
        emit confirmarRequested(f);
    });
}

void RegistrarEntradaPage::setZonas(const QStringList& zonas) {
    const QSignalBlocker b(cmbZona);
    cmbZona->clear();
    cmbZona->addItems(zonas);
}

void RegistrarEntradaPage::setCajonesDisponibles(const QStringList& cajones) {
    {
        const QSignalBlocker b(cmbCajon);
        cmbCajon->clear();
        cmbCajon->addItems(cajones);
    }
    setDisponibilidad(!cajones.isEmpty(), cajones.isEmpty() ? "Sin cajones disponibles" : "Disponible");
    actualizarResumen();
}

void RegistrarEntradaPage::setDisponibilidad(bool disponible, const QString& texto) {
    entradaDisponible = disponible;
    lblDisponible->setText(texto);
    lblSinEstancia->setText("✓ Sin otra estancia activa");
    lblSinEstancia->setVisible(disponible);
    actualizarResumen();
}

void RegistrarEntradaPage::mostrarNoEncontrado(const QString& mensaje) {
    limpiar();
    lblEstadoConsulta->setText(mensaje);
    lblEstadoConsulta->setProperty("tipo", "error");
    ui::repolish(lblEstadoConsulta);
}

void RegistrarEntradaPage::mostrarBeneficiario(const BeneficiarioInfo& info) {
    actual = info;
    lblNombre->setText(info.nombre);
    lblTipo->setText(info.tipo);
    lblIdentificador->setText(info.identificador);
    lblAutorizacion->setText(info.autorizacion);
    lblAutorizacion->setProperty("tono", info.autorizacionVigente ? "verde" : "ambar");
    ui::repolish(lblAutorizacion);
    lblDetalleAut->setText(info.detalleAutorizacion);
    lblEstadoConsulta->setText("Beneficiario encontrado. Verifica los datos antes de continuar.");
    lblEstadoConsulta->setProperty("tipo", "ok");
    ui::repolish(lblEstadoConsulta);

    {
        const QSignalBlocker zona(cmbZona);
        const QSignalBlocker cajon(cmbCajon);
        cmbZona->clear();
        cmbCajon->clear();
        if (!info.zona.isEmpty()) cmbZona->addItem(info.zona);
        if (!info.cajon.isEmpty()) cmbCajon->addItem(info.cajon);
    }
    cmbZona->setEnabled(false);
    cmbCajon->setEnabled(false);
    entradaDisponible = info.puedeIngresar && !info.cajon.isEmpty();
    lblDisponible->setText(info.estadoEntrada.isEmpty() ? "Cajón asignado" : info.estadoEntrada);
    lblSinEstancia->setVisible(entradaDisponible);

    for (auto* b : grupoVehiculos->buttons()) { grupoVehiculos->removeButton(b); }
    while (auto* it = listaVehiculos->takeAt(0)) {
        if (auto* w = it->widget()) { w->hide(); w->deleteLater(); }
        delete it;
    }
    for (const auto& veh : info.vehiculos) {
        auto* op = new QRadioButton(veh.placa + "\n" + veh.marca + " · " + veh.modelo);
        op->setObjectName("opcionVehiculo");
        grupoVehiculos->addButton(op, veh.idVehiculo);
        listaVehiculos->addWidget(op);
    }
    if (info.vehiculos.isEmpty())
        listaVehiculos->addWidget(ui::label("El beneficiario no tiene vehículos registrados.", "lblVacio"));
    else if (info.vehiculos.size() == 1)
        grupoVehiculos->buttons().first()->setChecked(true);
    actualizarResumen();
}

void RegistrarEntradaPage::actualizarResumen() {
    auto* vehiculo = grupoVehiculos->checkedButton();
    const bool v1 = actual.encontrado;
    const bool v2 = v1 && actual.autorizacionVigente;
    const bool v3 = vehiculo != nullptr;
    const bool v4 = entradaDisponible && !cmbCajon->currentText().isEmpty();
    lblResBenef->setText(v1 ? actual.nombre + " · " + actual.identificador : "—");
    lblResVehiculo->setText(v3 ? vehiculo->text().replace('\n', " · ") : "—");
    lblResUbicacion->setText(v4 ? cmbZona->currentText() + " · " + cmbCajon->currentText() : "—");
    const int ok = int(v1) + int(v2) + int(v3) + int(v4);
    btnConfirmar->setEnabled(ok == 4);
    lblValidaciones->setText(ok == 4 ? "Validaciones correctas: la entrada puede confirmarse."
                                      : QString("Solo se habilita con las 4 validaciones correctas (%1/4).").arg(ok));
    lblPaso->setText(QString("%1 Identidad   →  %2 Autorización   →  %3 Vehículo   →  %4 Cajón   →  Confirmación")
                         .arg(v1 ? "✓" : "→").arg(v2 ? "✓" : "").arg(v3 ? "✓" : "").arg(v4 ? "✓" : ""));
}

void RegistrarEntradaPage::limpiar() {
    actual = BeneficiarioInfo{};
    entradaDisponible = false;
    cmbZona->setEnabled(true);
    cmbCajon->setEnabled(true);
    {
        const QSignalBlocker zona(cmbZona);
        const QSignalBlocker cajon(cmbCajon);
        cmbZona->clear();
        cmbCajon->clear();
    }
    txtIdentificador->clear();
    for (auto* l : {lblNombre, lblTipo, lblIdentificador, lblResBenef, lblResVehiculo, lblResUbicacion}) l->setText("—");
    lblAutorizacion->setText("—");
    lblAutorizacion->setProperty("tono", "gris");
    ui::repolish(lblAutorizacion);
    lblDetalleAut->clear();
    lblEstadoConsulta->clear();
    for (auto* b : grupoVehiculos->buttons()) grupoVehiculos->removeButton(b);
    while (auto* it = listaVehiculos->takeAt(0)) {
        if (auto* w = it->widget()) { w->hide(); w->deleteLater(); }
        delete it;
    }
    actualizarResumen();
}

void RegistrarEntradaPage::mostrarEntradaRegistrada(const ComprobanteMovimiento& c) {
    auto* ventana = BaseWindow::de(this);
    if (!ventana) return;
    ModalSpec s;
    s.etiqueta = "✓ OPERACIÓN COMPLETADA";
    s.titulo = "Entrada registrada";
    s.texto = "El ingreso quedó registrado correctamente.";
    s.tono = "exito";
    s.filas = {{"Folio generado", c.folio}, {"Beneficiario", c.beneficiario}, {"Placas", c.placa},
               {"Cajón", c.cajon}, {"Fecha de entrada", c.fecha}, {"Hora de entrada", c.horaEntrada}};
    s.nota = "El vehículo ya puede ingresar al cajón asignado.";
    s.tonoNota = "exito";
    s.botones = {{"Ir al dashboard", "chip"}, {"Registrar otra entrada", "primario"}};
    ventana->mostrarModal(s, [this](int i) {
        if (i == 0) emit irDashboardRequested();
        limpiar();
    });
}
