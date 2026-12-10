#include "AltasBajasPage.h"
#include "UiUtils.h"

#include <QComboBox>
#include <QMessageBox>
#include "BaseWindow.h"
#include <QVBoxLayout>

AltasBajasPage::AltasBajasPage(QWidget* parent) : QWidget(parent) {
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

    cmbTipo = new QComboBox;
    cmbTipo->setObjectName("cmbTipoBeneficiario");
    cmbTipo->setProperty("filtro", true);
    cmbTipo->addItem("Docentes", "Docente");
    cmbTipo->addItem("Estudiantes", "Estudiante");
    cmbTipo->setFixedWidth(280);
    v->addWidget(cmbTipo);

    tblBeneficiarios = new QTableWidget;
    tblBeneficiarios->setObjectName("tblBeneficiarios");
    ui::configurarTabla(tblBeneficiarios, {"Número de trabajador", "Nombre", "Correo", "Estado"});
    tblBeneficiarios->setToolTip("Doble clic en un registro para darlo de alta o de baja");
    v->addWidget(tblBeneficiarios, 1);

    lblNota = ui::label("Nota. Doble clic en un registro para darlo de alta o de baja.", "lblNota");
    lblNota->setWordWrap(true);
    v->addWidget(lblNota);

    connect(cmbTipo, &QComboBox::currentIndexChanged, this, [this] {
        tblBeneficiarios->horizontalHeaderItem(0)->setText(
            tipoSeleccionado() == "Docente" ? "Número de trabajador" : "Número de boleta");
        tblBeneficiarios->setRowCount(0);
        emit tipoCambiado(tipoSeleccionado());
    });
    connect(tblBeneficiarios, &QTableWidget::cellDoubleClicked, this,
            [this](int fila, int) { confirmarCambio(fila); });
}

void AltasBajasPage::setPeriodo(const QString& periodo) { lblTitulo->setText("Periodo Escolar " + periodo); }
void AltasBajasPage::setNota(const QString& nota) { lblNota->setText("Nota. " + nota); }
QString AltasBajasPage::tipoSeleccionado() const { return cmbTipo->currentData().toString(); }

void AltasBajasPage::setBeneficiarios(const QVector<BeneficiarioFila>& filas) {
    tblBeneficiarios->setSortingEnabled(false);
    tblBeneficiarios->setRowCount(filas.size());
    for (int f = 0; f < filas.size(); ++f) {
        const auto& b = filas[f];
        const QStringList celdas = {b.identificador, b.nombre, b.correo, b.activo ? "Activo" : "Desactivado"};
        for (int c = 0; c < celdas.size(); ++c)
            tblBeneficiarios->setItem(f, c, new QTableWidgetItem(celdas[c]));
        tblBeneficiarios->item(f, 0)->setData(Qt::UserRole, b.idBeneficiario);
        tblBeneficiarios->item(f, 0)->setData(Qt::UserRole + 1, b.activo);
        tblBeneficiarios->item(f, 0)->setData(Qt::UserRole + 2, b.identificador);
    }
    tblBeneficiarios->setSortingEnabled(true);
}

void AltasBajasPage::confirmarCambio(int fila) {
    const auto* item = tblBeneficiarios->item(fila, 0);
    if (!item) return;
    const QString identificador = item->data(Qt::UserRole + 2).toString();
    if (identificador.isEmpty()) {
        if (auto* ventana = BaseWindow::de(this))
            ventana->mostrarMensaje("No se pudo identificar al beneficiario seleccionado.", true);
        return;
    }
    const bool activar = !item->data(Qt::UserRole + 1).toBool();
    const QString pregunta = QString("¿%1 a %2?")
        .arg(activar ? "Dar de alta" : "Dar de baja", tblBeneficiarios->item(fila, 1)->text());
    if (auto* ventana = BaseWindow::de(this)) {
        ModalSpec m;
        m.etiqueta = "CONFIRMACIÓN";
        m.titulo = pregunta;
        m.botones = {{"Cancelar", "chip"}, {activar ? "Dar de alta" : "Dar de baja", "primario"}};
        ventana->mostrarModal(m, [this, identificador, activar](int i) {
            if (i == 1) emit cambiarEstadoRequested(identificador, activar);
        });
    } else if (QMessageBox::question(this, "UPARK", pregunta) == QMessageBox::Yes) {
        emit cambiarEstadoRequested(identificador, activar);
    }
}
