#include "HistorialPage.h"
#include "UiUtils.h"

#include <QComboBox>
#include <QDateEdit>
#include <QGridLayout>

HistorialPage::HistorialPage(QWidget* parent) : QWidget(parent) {
    auto* raiz = new QVBoxLayout(this);
    raiz->setContentsMargins(0, 0, 0, 0);
    auto* tarjeta = new QFrame;
    tarjeta->setObjectName("tarjetaBlanca");
    raiz->addWidget(tarjeta);
    auto* v = new QVBoxLayout(tarjeta);
    v->setContentsMargins(55, 40, 53, 40);
    v->setSpacing(24);

    lblTitulo = ui::label("Periodo Escolar", "lblTitulo");
    v->addWidget(lblTitulo);

    cmbZona = new QComboBox;
    cmbOperador = new QComboBox;
    cmbTurno = new QComboBox;
    dateFecha = new QDateEdit(QDate::currentDate());
    dateFecha->setCalendarPopup(true);
    dateFecha->setDisplayFormat("dd/MM/yyyy");
    cmbZona->setObjectName("cmbZona");
    cmbOperador->setObjectName("cmbOperador");
    cmbTurno->setObjectName("cmbTurno");
    dateFecha->setObjectName("dateFecha");

    auto* grid = new QGridLayout;
    grid->setHorizontalSpacing(16);
    grid->setVerticalSpacing(8);
    const QVector<QPair<QString, QWidget*>> campos = {
        {"Zona", cmbZona}, {"Fecha", dateFecha}, {"Operador", cmbOperador}, {"Turno", cmbTurno}};
    for (int i = 0; i < campos.size(); ++i) {
        grid->addWidget(ui::label(campos[i].first, "lblFiltro"), 0, i);
        campos[i].second->setProperty("filtro", true);
        grid->addWidget(campos[i].second, 1, i);
        grid->setColumnStretch(i, 1);
    }
    v->addLayout(grid);

    tblAccesos = new QTableWidget;
    tblAccesos->setObjectName("tblAccesos");
    ui::configurarTabla(tblAccesos, {"Beneficiario", "Número de trabajador", "Placas",
                                     "Hora de entrada", "Hora de salida", "Fecha"});
    v->addWidget(tblAccesos, 1);
    lblVacio = ui::label("No hay movimientos para los filtros seleccionados.", "lblVacio");
    lblVacio->setAlignment(Qt::AlignCenter);
    v->addWidget(lblVacio);

    setOpcionesFiltros({}, {}, {});
    auto avisar = [this] { emit filtrosCambiados(filtros()); };
    for (auto* c : {cmbZona, cmbOperador, cmbTurno})
        connect(c, &QComboBox::currentIndexChanged, this, avisar);
    connect(dateFecha, &QDateEdit::dateChanged, this, avisar);
}

void HistorialPage::setPeriodo(const QString& periodo) { lblTitulo->setText("Periodo Escolar " + periodo); }

void HistorialPage::setOpcionesFiltros(const QStringList& zonas, const QStringList& operadores,
                                       const QStringList& turnos) {
    auto llenar = [](QComboBox* c, const QString& todos, const QStringList& opciones) {
        const QSignalBlocker bloqueo(c);
        c->clear();
        c->addItem(todos, QString());
        for (const auto& o : opciones) c->addItem(o, o);
    };
    llenar(cmbZona, "Todas las zonas", zonas);
    llenar(cmbOperador, "Todos los operadores", operadores);
    llenar(cmbTurno, "Todos los turnos", turnos);
}

FiltrosHistorial HistorialPage::filtros() const {
    return {cmbZona->currentData().toString(), cmbOperador->currentData().toString(),
            cmbTurno->currentData().toString(), dateFecha->date()};
}

void HistorialPage::setRegistros(const QVector<AccesoFila>& filas) {
    tblAccesos->setSortingEnabled(false);
    tblAccesos->setRowCount(filas.size());
    for (int f = 0; f < filas.size(); ++f) {
        const auto& r = filas[f];
        const QStringList celdas = {r.tipo, r.identificador, r.placa, r.horaEntrada, r.horaSalida, r.fecha};
        for (int c = 0; c < celdas.size(); ++c)
            tblAccesos->setItem(f, c, new QTableWidgetItem(celdas[c]));
    }
    tblAccesos->setSortingEnabled(true);
    lblVacio->setVisible(filas.isEmpty());
}
