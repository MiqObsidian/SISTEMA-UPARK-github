#include "VehiculosDentroPage.h"
#include "UiUtils.h"

#include <QComboBox>
#include <QDateEdit>
#include <QGridLayout>
#include <QLineEdit>

VehiculosDentroPage::VehiculosDentroPage(QWidget* parent) : QWidget(parent) {
    auto* raiz = new QVBoxLayout(this);
    raiz->setContentsMargins(0, 0, 0, 0);
    auto* marco = new QFrame;
    marco->setObjectName("tarjetaBlanca");
    raiz->addWidget(marco);
    auto* v = new QVBoxLayout(marco);
    v->setContentsMargins(32, 28, 32, 28);
    v->setSpacing(14);
    v->addWidget(ui::encabezadoPagina("Vehículos dentro", "Consulta las estancias activas en el estacionamiento."));

    auto* banner = new QFrame;
    banner->setObjectName("bannerResumen");
    auto* hb = new QHBoxLayout(banner);
    hb->setContentsMargins(16, 12, 20, 12);
    hb->setSpacing(14);
    lblTotal = ui::label("0", "lblDatoValor");
    auto* txt = new QVBoxLayout;
    txt->setSpacing(0);
    txt->addWidget(ui::label("vehículos actualmente dentro", "lblTituloSeccion"));
    lblDistribucion = ui::label(QString(), "lblSubtitulo");
    txt->addWidget(lblDistribucion);
    hb->addWidget(lblTotal);
    hb->addLayout(txt, 1);
    auto* ins = ui::label("Estancias activas", "insignia");
    ins->setProperty("tono", "verde");
    hb->addWidget(ins);
    v->addWidget(banner);

    auto* g = new QGridLayout;
    g->setHorizontalSpacing(14);
    txtPlaca = new QLineEdit;
    txtPlaca->setPlaceholderText("Ej. UPI-023-A");
    txtPlaca->setObjectName("txtFiltroPlaca");
    txtFolio = new QLineEdit;
    txtFolio->setPlaceholderText("Ej. 0315");
    txtFolio->setObjectName("txtFiltroFolio");
    cmbZona = new QComboBox;
    cmbZona->setObjectName("cmbFiltroZona");
    dateFecha = new QDateEdit(QDate::currentDate());
    dateFecha->setObjectName("dateFiltroEntrada");
    dateFecha->setCalendarPopup(true);
    dateFecha->setDisplayFormat("dd/MM/yyyy");
    cmbZona->setProperty("campo", true);
    dateFecha->setProperty("campo", true);
    const QVector<QPair<QString, QWidget*>> campos = {{"Placas", txtPlaca}, {"Folio", txtFolio},
                                                      {"Zona", cmbZona}, {"Fecha de entrada", dateFecha}};
    for (int i = 0; i < campos.size(); ++i) {
        g->addWidget(ui::label(campos[i].first, "lblFiltro"), 0, i);
        g->addWidget(campos[i].second, 1, i);
        g->setColumnStretch(i, 1);
    }
    v->addLayout(g);

    auto* hf = new QHBoxLayout;
    hf->addWidget(ui::label("Estancias activas", "lblTituloSeccion"), 1);
    auto* btnLimpiar = ui::button("Limpiar filtros", "btnLimpiarFiltros", "chip");
    auto* btnBuscar = ui::button("Buscar", "btnBuscarEstancias", "primario");
    hf->addWidget(btnLimpiar);
    hf->addWidget(btnBuscar);
    v->addLayout(hf);

    tabla = new QTableWidget;
    tabla->setObjectName("tblEstancias");
    ui::configurarTabla(tabla, {"Folio", "Placas", "Beneficiario", "Zona", "Cajón", "Entrada", "Transcurrido", "Estado"});
    tabla->setMinimumHeight(64 + 54 * 4 + 4);
    const int anchos[] = {80, 130, 0, 130, 110, 100, 130, 110};
    for (int c = 0; c < 8; ++c)
        if (anchos[c]) { tabla->horizontalHeader()->setSectionResizeMode(c, QHeaderView::Fixed); tabla->setColumnWidth(c, anchos[c]); }
    v->addWidget(tabla, 1);
    lblVacio = ui::label("No hay estancias activas para los filtros seleccionados.", "lblVacio");
    lblVacio->setAlignment(Qt::AlignCenter);
    v->addWidget(lblVacio);

    auto* pie = new QHBoxLayout;
    lblMostrando = ui::label(QString(), "lblSubtitulo");
    btnAnterior = ui::button("Anterior", "btnAnterior", "chip");
    lblPagina = ui::label("1", "paginaActual");
    lblPagina->setAlignment(Qt::AlignCenter);
    btnSiguiente = ui::button("Siguiente", "btnSiguiente", "chip");
    pie->addWidget(lblMostrando, 1);
    pie->addWidget(btnAnterior);
    pie->addWidget(lblPagina);
    pie->addWidget(btnSiguiente);
    v->addLayout(pie);
    v->addWidget(ui::label("Solo consulta. Para liberar un cajón, confirma la salida física en Registrar salida.", "notaAmarilla"));

    setZonas({});
    connect(btnBuscar, &QPushButton::clicked, this, [this] { emit buscarRequested(filtros()); });
    connect(btnLimpiar, &QPushButton::clicked, this, [this] {
        txtPlaca->clear();
        txtFolio->clear();
        cmbZona->setCurrentIndex(0);
        dateFecha->setDate(QDate::currentDate());
        emit limpiarFiltrosRequested();
    });
    connect(btnAnterior, &QPushButton::clicked, this, [this] { emit paginaSolicitada(-1); });
    connect(btnSiguiente, &QPushButton::clicked, this, [this] { emit paginaSolicitada(+1); });
    btnAnterior->setEnabled(false);
    btnSiguiente->setEnabled(false);
}

void VehiculosDentroPage::setZonas(const QStringList& zonas) {
    const QString zonaSeleccionada = cmbZona->currentData().toString();
    cmbZona->clear();
    cmbZona->addItem("Todas las zonas", QString());
    for (const auto& z : zonas) cmbZona->addItem(z, z);
    const int indiceZona = cmbZona->findData(zonaSeleccionada);
    cmbZona->setCurrentIndex(indiceZona < 0 ? 0 : indiceZona);
    lblDistribucion->setText(zonas.isEmpty() ? QString() : "Distribuidos en " + zonas.join(", ") + ".");
}

FiltrosEstancias VehiculosDentroPage::filtros() const {
    return {txtPlaca->text().trimmed(), txtFolio->text().trimmed(), cmbZona->currentData().toString(), dateFecha->date()};
}

void VehiculosDentroPage::setEstancias(const QVector<EstanciaFila>& filas, int total, int desde,
                                        int totalActivas) {
    lblTotal->setText(QString::number(totalActivas < 0 ? total : totalActivas));
    tabla->setRowCount(filas.size());
    for (int f = 0; f < filas.size(); ++f) {
        const auto& e = filas[f];
        const QStringList c = {e.folio, e.placa, e.beneficiario, e.zona, e.cajon, e.entrada, e.transcurrido, QString()};
        for (int i = 0; i < c.size(); ++i) tabla->setItem(f, i, new QTableWidgetItem(c[i]));
        ui::ponerInsignia(tabla, f, 7, e.estado, "verde");
    }
    lblVacio->setVisible(filas.isEmpty());
    lblMostrando->setText(filas.isEmpty() ? QString()
                                          : QString("Mostrando %1–%2 de %3 vehículos").arg(desde).arg(desde + filas.size() - 1).arg(total));
}

void VehiculosDentroPage::setPagina(int pagina, int paginas) {
    lblPagina->setText(QString::number(pagina));
    btnAnterior->setEnabled(pagina > 1);
    btnSiguiente->setEnabled(pagina < paginas);
}
