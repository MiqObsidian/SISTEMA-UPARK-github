#include "VehiculosPage.h"
#include "UiUtils.h"

#include <QHBoxLayout>
#include <QMessageBox>
#include <QLabel>
#include <QPixmap>
#include "BaseWindow.h"

VehiculosPage::VehiculosPage(QWidget* parent) : QWidget(parent) {
    auto* raiz = new QVBoxLayout(this);
    raiz->setContentsMargins(0, 0, 0, 0);
    auto* tarjeta = new QFrame;
    tarjeta->setObjectName("tarjetaBlanca");
    raiz->addWidget(tarjeta);

    auto* v = new QVBoxLayout(tarjeta);
    v->setContentsMargins(55, 40, 49, 40);
    v->setSpacing(28);
    v->addWidget(ui::label("Vehículos registrados", "lblTitulo"));

    layoutTarjetas = new QHBoxLayout;
    layoutTarjetas->setSpacing(56);
    v->addLayout(layoutTarjetas);

    btnAgregar = ui::button("Agregar nuevo", "btnAgregarVehiculo", "primario");
    v->addWidget(btnAgregar, 0, Qt::AlignRight);
    auto* nota = ui::label("Nota. Solo un vehículo puede estar dentro del estacionamiento de UPIICSA a la vez.", "lblNota");
    nota->setWordWrap(true);
    v->addWidget(nota);
    v->addStretch();
    connect(btnAgregar, &QPushButton::clicked, this, &VehiculosPage::agregarRequested);
    setVehiculos({});
}

void VehiculosPage::setVehiculos(const QVector<VehiculoView>& vehiculos) {
    while (auto* item = layoutTarjetas->takeAt(0)) {
        if (auto* w = item->widget()) {
            w->hide();
            w->deleteLater();
        }
        delete item;
    }
    // Siempre 3 espacios, como en Figma; los libres muestran estado vacío.
    for (int i = 0; i < kMaxVehiculos; ++i)
        layoutTarjetas->addWidget(crearTarjeta(i + 1, vehiculos.value(i)), 1);
    btnAgregar->setEnabled(vehiculos.size() < kMaxVehiculos);
}

QWidget* VehiculosPage::crearTarjeta(int numero, const VehiculoView& v) {
    const bool vacio = v.idVehiculo == 0;
    auto* card = new QFrame;
    card->setObjectName("tarjetaVehiculo");
    auto* col = new QVBoxLayout(card);
    col->setContentsMargins(0, 0, 0, 0);
    col->setSpacing(0);

    auto* media = new QFrame;
    media->setObjectName("mediaVehiculo");
    media->setFixedHeight(244);
    auto* capaImagen = new QVBoxLayout(media);
    capaImagen->setContentsMargins(12, 12, 12, 12);
    auto* imagen = new QLabel;
    imagen->setAlignment(Qt::AlignCenter);
    imagen->setMinimumSize(1, 1);   // evita que la imagen ensanche la tarjeta
    const QPixmap foto(QString(":/img/carro%1.png").arg(numero));
    if (!foto.isNull())
        imagen->setPixmap(foto.scaled(260, 220, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    capaImagen->addWidget(imagen);
    col->addWidget(media);

    auto* texto = new QVBoxLayout;
    texto->setContentsMargins(16, 16, 16, 16);
    texto->setSpacing(4);
    texto->addWidget(ui::label(QString("Vehículo %1").arg(numero), "lblNombreVehiculo"));
    texto->addSpacing(28);
    if (vacio) {
        texto->addWidget(ui::label("Sin vehículo registrado", "lblDatoVehiculo"));
        texto->addWidget(ui::label(" ", "lblDatoVehiculo"));
        texto->addWidget(ui::label(" ", "lblDatoVehiculo"));
    } else {
        for (const QString& linea : {"Placa: " + v.placa, "Marca: " + v.marca, "Modelo: " + v.modelo}) {
            auto* l = ui::label(linea, "lblDatoVehiculo");
            l->setTextFormat(Qt::PlainText);
            texto->addWidget(l);
        }
    }
    texto->addSpacing(28);

    auto* acciones = new QHBoxLayout;
    acciones->setSpacing(8);
    auto* btnEditar = ui::button("Editar", "btnEditarVehiculo", "editar");
    auto* btnEliminar = ui::button("Eliminar", "btnEliminarVehiculo", "eliminar");
    btnEditar->setIcon(QIcon(":/img/editar.png"));
    btnEliminar->setIcon(QIcon(":/img/eliminar.png"));
    btnEditar->setEnabled(!vacio);
    btnEliminar->setEnabled(!vacio);
    acciones->addStretch();
    acciones->addWidget(btnEditar);
    acciones->addWidget(btnEliminar);
    texto->addLayout(acciones);
    col->addLayout(texto);

    connect(btnEditar, &QPushButton::clicked, this, [this, v] { emit editarRequested(v); });
    connect(btnEliminar, &QPushButton::clicked, this, [this, v] {
        const QString pregunta = "¿Dar de baja el vehículo " + v.placa + "?";
        if (auto* ventana = BaseWindow::de(this)) {
            ModalSpec m;
            m.etiqueta = "CONFIRMACIÓN";
            m.titulo = pregunta;
            m.botones = {{"Cancelar", "chip"}, {"Dar de baja", "primario"}};
            ventana->mostrarModal(m, [this, v](int i) { if (i == 1) emit eliminarRequested(v.idVehiculo); });
        } else if (QMessageBox::question(this, "UPARK", pregunta) == QMessageBox::Yes) {
            emit eliminarRequested(v.idVehiculo);
        }
    });
    return card;
}
