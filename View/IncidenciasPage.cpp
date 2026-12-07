#include "IncidenciasPage.h"
#include "UiUtils.h"

#include <QComboBox>
#include <QGridLayout>
#include <QLineEdit>
#include <QPushButton>
#include <QSignalBlocker>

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
    chipResueltas = ui::label("0 resueltas hoy", "insignia");
    chipResueltas->setProperty("tono", "verde");
    for (auto* c : {chipActivas, chipResueltas}) chips->addWidget(c);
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
    cmbTipo->setEditable(true);
    cmbTipo->setInsertPolicy(QComboBox::NoInsert);
    cmbTipo->lineEdit()->setMaxLength(200);
    cmbRegistro = new QComboBox;
    cmbRegistro->setObjectName("cmbEstanciaIncidencia");
    txtDescripcion = new QLineEdit;
    txtDescripcion->setObjectName("txtDescripcionIncidencia");
    txtDescripcion->setMaxLength(200);
    cmbTipo->setProperty("campo", true);
    cmbRegistro->setProperty("campo", true);
    g->addWidget(ui::label("Tipo de incidencia *", "lblFiltro"), 1, 0);
    g->addWidget(ui::label("Estancia activa relacionada *", "lblFiltro"), 1, 1, 1, 2);
    g->addWidget(cmbTipo, 2, 0);
    g->addWidget(cmbRegistro, 2, 1, 1, 2);
    g->addWidget(ui::label("Descripción *", "lblFiltro"), 3, 0, 1, 3);
    g->addWidget(txtDescripcion, 4, 0, 1, 3);
    lblError = ui::label("La incidencia se registrará como Abierta con la fecha actual.", "lblSubtitulo");
    g->addWidget(lblError, 5, 0, 1, 2);
    btnRegistrar = ui::button("Registrar incidencia", "btnRegistrarIncidencia", "primario");
    g->addWidget(btnRegistrar, 5, 2);
    btnRegistrar->setEnabled(false);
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
    ui::configurarTabla(tabla, {"Tipo / Descripción", "Beneficiario", "Vehículo", "Fecha", "Estado"});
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
        const QString tipo = cmbTipo->currentText().trimmed();
        const QString idRegistro = cmbRegistro->currentData().toString();
        const QString desc = txtDescripcion->text().trimmed();
        if (tipo.isEmpty() || idRegistro.isEmpty() || desc.isEmpty()) {
            lblError->setText("Selecciona un tipo y una estancia activa, y escribe la descripción.");
            lblError->setObjectName("lblError");
            lblError->style()->unpolish(lblError);
            lblError->style()->polish(lblError);
            return;
        }
        emit registrarRequested({tipo, idRegistro, desc});
    });
    connect(cmbFiltroEstado, &QComboBox::currentIndexChanged, this,
            [this] { emit filtroCambiado(cmbFiltroEstado->currentData().toString()); });
}

void IncidenciasPage::setTipos(const QStringList& tipos) {
    const QString tipoSeleccionado = cmbTipo->currentText();
    cmbTipo->clear();
    cmbTipo->addItems(tipos);
    cmbTipo->setEditText(tipoSeleccionado);
}

void IncidenciasPage::setEstados(const QStringList& estados) {
    const QString estadoSeleccionado = cmbFiltroEstado->currentData().toString();
    const QSignalBlocker b(cmbFiltroEstado);
    cmbFiltroEstado->clear();
    cmbFiltroEstado->addItem("Todos los estados", QString());
    for (const auto& e : estados) cmbFiltroEstado->addItem(e, e);
    const int indice = cmbFiltroEstado->findData(estadoSeleccionado);
    cmbFiltroEstado->setCurrentIndex(indice < 0 ? 0 : indice);
}

void IncidenciasPage::setEstancias(const QVector<IncidenciaEstancia>& estancias) {
    const QString folioSeleccionado = cmbRegistro->currentData().toString();
    const QSignalBlocker b(cmbRegistro);
    cmbRegistro->clear();
    cmbRegistro->addItem(estancias.isEmpty() ? "No hay estancias activas" : "Selecciona una estancia",
                         QString());
    for (const IncidenciaEstancia& estancia : estancias) {
        const QString texto = QString("Folio %1 · %2 · %3")
                                  .arg(estancia.folio, estancia.placa, estancia.beneficiario);
        cmbRegistro->addItem(texto, estancia.folio);
    }
    const int indice = cmbRegistro->findData(folioSeleccionado);
    cmbRegistro->setCurrentIndex(indice < 0 ? 0 : indice);
    btnRegistrar->setEnabled(!estancias.isEmpty());
}

void IncidenciasPage::setResumen(int activas, int resueltas) {
    chipActivas->setText(QString("%1 incidencias activas").arg(activas));
    chipResueltas->setText(QString("%1 resueltas hoy").arg(resueltas));
}

QString IncidenciasPage::filtroEstado() const {
    return cmbFiltroEstado->currentData().toString();
}

void IncidenciasPage::setIncidencias(const QVector<IncidenciaFila>& filas, int total) {
    tabla->setRowCount(filas.size());
    for (int f = 0; f < filas.size(); ++f) {
        const auto& i = filas[f];
        const QStringList c = {i.tipo + "\n" + i.descripcion, i.beneficiario.isEmpty() ? "No aplica" : i.beneficiario,
                               i.vehiculo.isEmpty() ? "No aplica" : i.vehiculo, i.fechaHora, QString()};
        for (int k = 0; k < c.size(); ++k) tabla->setItem(f, k, new QTableWidgetItem(c[k]));
        const QString e = i.estado.toLower();
        ui::ponerInsignia(tabla, f, 4, i.estado,
                          e.contains("abierta") ? "ambar" : e.contains("resuelta") ? "verde" : "gris");
    }
    lblVacio->setVisible(filas.isEmpty());
    lblPie->setText(filas.isEmpty() ? QString()
                                    : QString("Mostrando 1–%1 de %2 incidencias · Registradas por el equipo de operación")
                                          .arg(filas.size()).arg(total));
}

void IncidenciasPage::limpiarFormulario() {
    cmbTipo->setCurrentIndex(-1);
    cmbTipo->setEditText(QString());
    cmbRegistro->setCurrentIndex(0);
    txtDescripcion->clear();
    lblError->setText("La incidencia se registrará como Abierta con la fecha actual.");
    lblError->setObjectName("lblSubtitulo");
    lblError->style()->unpolish(lblError);
    lblError->style()->polish(lblError);
}
