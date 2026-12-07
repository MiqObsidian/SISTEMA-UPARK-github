#include "RegistroVehiculoPage.h"
#include "BackgroundFrame.h"
#include "UiUtils.h"

#include <QGraphicsDropShadowEffect>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QRegularExpression>
#include <QRegularExpressionValidator>
#include <QGraphicsDropShadowEffect>

RegistroVehiculoPage::RegistroVehiculoPage(QWidget* parent) : QWidget(parent) {
    auto* raiz = new QVBoxLayout(this);
    raiz->setContentsMargins(0, 0, 0, 0);
    auto* fondo = new BackgroundFrame(":/img/fondo_registro.png");
    raiz->addWidget(fondo);

    auto* v = new QVBoxLayout(fondo);
    v->setContentsMargins(38, 35, 40, 32);
    v->setSpacing(28);

    auto* cabecera = new QHBoxLayout;
    cabecera->setContentsMargins(22, 0, 0, 0);
    cabecera->setSpacing(60);
    auto* titulo = ui::label("Registro de Vehículo", "lblTituloRegistro");
    auto* contorno = new QGraphicsDropShadowEffect(titulo);
    contorno->setBlurRadius(10);          // más grande = más difuso
    contorno->setOffset(0, 0);           // sin desplazamiento: rodea las letras
    contorno->setColor(QColor("#091955"));   // azul oscuro de UPARK (el que ya está)
    titulo->setGraphicsEffect(contorno);
    auto* sombra = new QGraphicsDropShadowEffect(titulo);   // legibilidad sobre la foto
    sombra->setBlurRadius(8);
    sombra->setOffset(0, 1);
    titulo->setGraphicsEffect(sombra);
    auto* avatar = ui::label(QString(), "lblAvatar");
    avatar->setFixedSize(60, 60);
    avatar->setPixmap(QPixmap(":/img/avatar.png"));
    avatar->setScaledContents(true);
    cabecera->addWidget(titulo);
    cabecera->addWidget(avatar);
    cabecera->addStretch();
    v->addLayout(cabecera);

    auto* tarjeta = new QFrame;
    tarjeta->setObjectName("tarjetaBlanca");
    auto* h = new QHBoxLayout(tarjeta);
    h->setContentsMargins(63, 30, 30, 27);
    h->setSpacing(74);

    auto* form = new QVBoxLayout;
    form->setSpacing(8);
    auto campo = [form](const QString& etiqueta, const char* nombre, int maximo) {
        form->addWidget(ui::label(etiqueta, "lblCampo"));
        auto* txt = new QLineEdit;
        txt->setObjectName(nombre);
        txt->setMaxLength(maximo);
        form->addWidget(txt);
        form->addSpacing(20);
        return txt;
    };
    // Longitudes iguales a las columnas VARCHAR de la base de datos.
    txtIdentificador = campo("Boleta / Numero de empleado", "txtIdentificador", 20);
    txtPlaca = campo("Placa", "txtPlaca", 9);
    txtMarca = campo("Marca", "txtMarca", 20);
    txtModelo = campo("Modelo", "txtModelo", 20);
    txtPlaca->setValidator(new QRegularExpressionValidator(
        QRegularExpression("[A-Za-z0-9\\- ]{0,9}"), txtPlaca));

    lblError = ui::label(QString(), "lblError");
    lblError->setWordWrap(true);
    lblError->hide();
    form->addWidget(lblError);

    auto* botones = new QHBoxLayout;
    botones->setSpacing(16);
    auto* btnCancelar = ui::button("Cancelar", "btnCancelar", "neutro");
    auto* btnRegistrar = ui::button("Registrar", "btnRegistrar", "primario");
    botones->addStretch();
    botones->addWidget(btnCancelar);
    botones->addWidget(btnRegistrar);
    form->addLayout(botones);
    form->addStretch();

    auto* foto = ui::label(QString(), "lblFotoRegistro");
    const QPixmap px(":/img/foto_registro.png");
    if (!px.isNull())
        foto->setPixmap(px.scaled(479, 600, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    foto->setAlignment(Qt::AlignCenter);
    foto->setMinimumWidth(360);

    h->addLayout(form, 1);
    h->addWidget(foto, 1);
    v->addWidget(tarjeta, 1);

    connect(btnRegistrar, &QPushButton::clicked, this, &RegistroVehiculoPage::validarYEnviar);
    connect(btnCancelar, &QPushButton::clicked, this, &RegistroVehiculoPage::limpiar);
    connect(txtModelo, &QLineEdit::returnPressed, this, &RegistroVehiculoPage::validarYEnviar);
}

void RegistroVehiculoPage::validarYEnviar() {
    RegistroVehiculoForm f;
    f.identificador = txtIdentificador->text().trimmed();
    // La columna Placas es VARCHAR(7): se guarda sin guiones ni espacios.
    f.placa = txtPlaca->text().toUpper().remove('-').remove(' ');
    f.marca = txtMarca->text().trimmed();
    f.modelo = txtModelo->text().trimmed();

    if (f.identificador.isEmpty() || f.placa.isEmpty() || f.marca.isEmpty() || f.modelo.isEmpty()) {
        mostrarError("Todos los campos son obligatorios");
        return;
    }
    if (f.placa.size() > 7) {
        mostrarError("La placa admite máximo 7 caracteres (sin contar guiones).");
        return;
    }
    lblError->hide();
    emit registrarRequested(f);
}

void RegistroVehiculoPage::setIdentificador(const QString& id) { txtIdentificador->setText(id); }

void RegistroVehiculoPage::limpiar() {
    for (auto* t : {txtIdentificador, txtPlaca, txtMarca, txtModelo}) t->clear();
    lblError->hide();
}

void RegistroVehiculoPage::mostrarError(const QString& texto) {
    lblError->setText(texto);
    lblError->show();
}
