#include "IncidenciasPage.h"
#include "UiUtils.h"

#include <QComboBox>
#include <QDateTimeEdit>
#include <QGridLayout>
#include <QLineEdit>

IncidenciasPage::IncidenciasPage(QWidget* parent) : QWidget(parent) {
    auto* raiz = new QVBoxLayout(this);
    raiz->setContentsMargins(0, 0, 0, 0);
    auto* marco = new QFrame;
    marco->setObjectName("tarjetaBlanca");
    raiz->addWidget(marco);
    auto* v = new QVBoxLayout(marco);
    v->setContentsMargins(32, 28, 32, 28);
    v->setSpacing(14);
    v->addWidget(ui::encabezadoPagina("Incidencias", "Registra y consulta eventos durante tu turno."));

    auto* chips = new QHBoxLayout;
    chips->setSpacing(8);
    chipActivas = ui::label("0 incidencias activas", "insignia");
    chipActivas->setProperty("tono", "ambar");
    chipAtencion = ui::label("0 en atención", "insignia");
    chipAtencion->setProperty("tono", "gris");
    chipResueltas = ui::label("0 resueltas hoy", "insignia");
    chipResueltas->setProperty("tono", "verde");
    for (auto* c : {chipActivas, chipAtencion, chipResueltas}) chips->addWidget(c);
    chips->addStretch();
    v->addLayout(chips);

    auto* form = new QFrame;
    form->setObjectName("tarjetaSeccion");
    auto* g = new QGridLayout(form);
    g->setContentsMargins(20, 18, 20, 18);
    g->setHorizontalSpacing(14);
    g->setVerticalSpacing(8);
    g->addWidget(ui::label("Nueva incidencia", "lblTituloSeccion"), 0, 0, 1, 3);
    cmbTipo = new QComboBox;
    cmbTipo->setObjectName("cmbTipoIncidencia");
    txtBeneficiario = new QLineEdit;
    txtBeneficiario->setObjectName("txtBeneficiarioIncidencia");
    txtVehiculo = new QLineEdit;
    txtVehiculo->setObjectName("txtVehiculoIncidencia");
    txtDescripcion = new QLineEdit;
    txtDescripcion->setObjectName("txtDescripcionIncidencia");
    dtFecha = new QDateTimeEdit(QDateTime::currentDateTime());
    dtFecha->setObjectName("dtFechaIncidencia");
    dtFecha->setButtonSymbols(QAbstractSpinBox::NoButtons);
    dtFecha->setDisplayFormat("dd/MM/yyyy · HH:mm 'h'");
    cmbEstado = new QComboBox;
    cmbEstado->setObjectName("cmbEstadoIncidencia");
    cmbTipo->setProperty("campo", true);
    cmbEstado->setProperty("campo", true);
    g->addWidget(ui::label("Tipo de incidencia *", "lblFiltro"), 1, 0);
    g->addWidget(ui::label("Beneficiario relacionado", "lblFiltro"), 1, 1);
    g->addWidget(ui::label("Vehículo relacionado", "lblFiltro"), 1, 2);
    g->addWidget(cmbTipo, 2, 0);
    g->addWidget(txtBeneficiario, 2, 1);
    g->addWidget(txtVehiculo, 2, 2);
    g->addWidget(ui::label("Descripción *", "lblFiltro"), 3, 0, 1, 3);
    g->addWidget(txtDescripcion, 4, 0, 1, 3);
    g->addWidget(ui::label("Fecha y hora", "lblFiltro"), 5, 0);
    g->addWidget(ui::label("Estado", "lblFiltro"), 5, 1);
    g->addWidget(dtFecha, 6, 0);
    g->addWidget(cmbEstado, 6, 1);
    auto* btnRegistrar = ui::button("Registrar incidencia", "btnRegistrarIncidencia", "primario");
    g->addWidget(btnRegistrar, 6, 2);
    lblError = ui::label("* Campos obligatorios. Beneficiario y vehículo son opcionales.", "lblSubtitulo");
    g->addWidget(lblError, 7, 0, 1, 3);
    for (int c = 0; c < 3; ++c) g->setColumnStretch(c, 1);
    v->addWidget(form);

    auto* hf = new QHBoxLayout;
    hf->addWidget(ui::label("Incidencias registradas", "lblTituloSeccion"), 1);
    cmbFiltroEstado = new QComboBox;
    cmbFiltroEstado->setObjectName("cmbFiltroEstadoIncidencia");
    cmbFiltroEstado->setProperty("campo", true);
    hf->addWidget(cmbFiltroEstado);
    v->addLayout(hf);

    tabla = new QTableWidget;
    tabla->setObjectName("tblIncidencias");
    ui::configurarTabla(tabla, {"Tipo / Descripción", "Beneficiario", "Vehículo", "Fecha y hora", "Estado"});
    tabla->verticalHeader()->setDefaultSectionSize(62);
    for (int c = 1; c < 5; ++c) tabla->horizontalHeader()->setSectionResizeMode(c, QHeaderView::Fixed);
    tabla->setColumnWidth(1, 170); tabla->setColumnWidth(2, 140); tabla->setColumnWidth(3, 170); tabla->setColumnWidth(4, 130);
    tabla->setMinimumHeight(64 + 62 * 3 + 4);
    v->addWidget(tabla, 1);
    lblVacio = ui::label("No hay incidencias registradas.", "lblVacio");
    lblVacio->setAlignment(Qt::AlignCenter);
    v->addWidget(lblVacio);
    lblPie = ui::label(QString(), "lblSubtitulo");
    v->addWidget(lblPie);

    setEstados({});
    connect(btnRegistrar, &QPushButton::clicked, this, [this] {
        const QString desc = txtDescripcion->text().trimmed();
        if (cmbTipo->currentText().isEmpty() || desc.isEmpty()) {
            lblError->setText("Completa los campos obligatorios (*).");
            lblError->setObjectName("lblError");
            lblError->style()->unpolish(lblError);
            lblError->style()->polish(lblError);
            return;
        }
        emit registrarRequested({cmbTipo->currentText(), txtBeneficiario->text().trimmed(), txtVehiculo->text().trimmed(),
                                 desc, cmbEstado->currentText(), dtFecha->dateTime()});
    });
    connect(cmbFiltroEstado, &QComboBox::currentIndexChanged, this,
            [this] { emit filtroCambiado(cmbFiltroEstado->currentData().toString()); });
}

void IncidenciasPage::setTipos(const QStringList& tipos) {
    cmbTipo->clear();
    cmbTipo->addItems(tipos);
}

void IncidenciasPage::setEstados(const QStringList& estados) {
    cmbEstado->clear();
    cmbEstado->addItems(estados);
    const QSignalBlocker b(cmbFiltroEstado);
    cmbFiltroEstado->clear();
    cmbFiltroEstado->addItem("Todos los estados", QString());
    for (const auto& e : estados) cmbFiltroEstado->addItem(e, e);
}

void IncidenciasPage::setResumen(int activas, int enAtencion, int resueltas) {
    chipActivas->setText(QString("%1 incidencias activas").arg(activas));
    chipAtencion->setText(QString("%1 en atención").arg(enAtencion));
    chipResueltas->setText(QString("%1 resueltas hoy").arg(resueltas));
}

void IncidenciasPage::setIncidencias(const QVector<IncidenciaFila>& filas, int total) {
    tabla->setRowCount(filas.size());
    for (int f = 0; f < filas.size(); ++f) {
        const auto& i = filas[f];
        const QStringList c = {i.tipo + "\n" + i.descripcion, i.beneficiario.isEmpty() ? "No aplica" : i.beneficiario,
                               i.vehiculo.isEmpty() ? "No aplica" : i.vehiculo, i.fechaHora, QString()};
        for (int k = 0; k < c.size(); ++k) tabla->setItem(f, k, new QTableWidgetItem(c[k]));
        const QString e = i.estado.toLower();
        ui::ponerInsignia(tabla, f, 4, i.estado, e.contains("activa") ? "ambar" : e.contains("resuelta") ? "verde" : "gris");
    }
    lblVacio->setVisible(filas.isEmpty());
    lblPie->setText(filas.isEmpty() ? QString()
                                    : QString("Mostrando 1–%1 de %2 incidencias · Registradas por el equipo de operación")
                                          .arg(filas.size()).arg(total));
}

void IncidenciasPage::limpiarFormulario() {
    txtBeneficiario->clear();
    txtVehiculo->clear();
    txtDescripcion->clear();
    dtFecha->setDateTime(QDateTime::currentDateTime());
    lblError->setText("* Campos obligatorios. Beneficiario y vehículo son opcionales.");
    lblError->setObjectName("lblSubtitulo");
    lblError->style()->unpolish(lblError);
    lblError->style()->polish(lblError);
}
