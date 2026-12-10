#include "RegistroBeneficiarioWindow.h"

#include <QAbstractItemView>
#include <QComboBox>
#include <QFrame>
#include <QLabel>
#include <QLineEdit>
#include <QPainter>
#include <QPolygonF>
#include <QPushButton>

// Triángulo del desplegable (va encima del combo y no recibe clics).
class FlechaCombo : public QWidget {
public:
    explicit FlechaCombo(QWidget* parent) : QWidget(parent) {
        setAttribute(Qt::WA_TransparentForMouseEvents);
    }

protected:
    void paintEvent(QPaintEvent*) override {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);
        p.setPen(Qt::NoPen);
        p.setBrush(QColor("#091955"));
        p.drawPolygon(QPolygonF({QPointF(0, 0), QPointF(width(), 0), QPointF(width() / 2.0, height())}));
    }
};

namespace {
QLabel* etiqueta(QWidget* padre, const QString& t, const char* nombre) {
    auto* l = new QLabel(t, padre);
    l->setObjectName(nombre);
    l->setWordWrap(true);
    l->setAlignment(Qt::AlignLeft | Qt::AlignTop);
    return l;
}
QLineEdit* campo(QWidget* padre, bool oculto = false) {
    auto* e = new QLineEdit(padre);
    e->setObjectName("campoRegistro");
    if (oculto) e->setEchoMode(QLineEdit::Password);
    return e;
}
}  // namespace

RegistroBeneficiarioWindow::RegistroBeneficiarioWindow(QWidget* parent) : QWidget(parent) {
    setObjectName("registroBeneficiario");
    setWindowTitle("UPARK - Registro");
    setMinimumSize(720, 520);

    foto = QPixmap(":/img/fondo_registro_beneficiario.png");
    logoImagen = QPixmap(":/img/logo_bienvenida.png");

    logoTarjeta = new QFrame(this);
    logoTarjeta->setObjectName("logoRegistro");
    logo = new QLabel(this);
    logo->setAlignment(Qt::AlignCenter);

    lblTitulo = etiqueta(this, "Comencemos tu registro", "lblTituloRegistroB");
    lblSubtitulo = etiqueta(this, "Regístrate como beneficiario para gestionar tu acceso al estacionamiento de UPIICSA.",
                            "lblSubtituloRegistroB");

    tarjetaForm = new QFrame(this);
    tarjetaForm->setObjectName("tarjetaFormRegistro");

    lblNombre = etiqueta(this, "Nombre", "lblCampoRegistroB");
    lblApellido = etiqueta(this, "Apellido", "lblCampoRegistroB");
    lblRol = etiqueta(this, "Tu rol", "lblCampoRegistroB");
    lblIdentificador = etiqueta(this, "Boleta/Número de empleado", "lblCampoRegistroB");
    lblCorreo = etiqueta(this, "Correo electrónico", "lblCampoRegistroB");
    lblContrasena = etiqueta(this, "Contraseña", "lblCampoRegistroB");
    for (auto* l : {lblNombre, lblApellido, lblRol, lblIdentificador, lblCorreo, lblContrasena}) l->setWordWrap(false);

    txtNombre = campo(this);
    txtApellido = campo(this);
    txtIdentificador = campo(this);
    txtCorreo = campo(this);
    txtContrasena = campo(this, true);
    txtNombre->setMaxLength(50);
    txtApellido->setMaxLength(50);
    txtIdentificador->setMaxLength(20);
    txtCorreo->setMaxLength(50);
    txtContrasena->setMaxLength(8);

    cmbRol = new QComboBox(this);
    cmbRol->setObjectName("campoRol");
    cmbRol->addItems({"Alumno", "Empleado de UPIICSA"});
    cmbRol->setCurrentIndex(-1);   // vacío hasta que el usuario elige
    cmbRol->setCursor(Qt::PointingHandCursor);
    cmbRol->view()->setObjectName("listaRol");
    // Ventana del desplegable sin marco del sistema, para que respete las esquinas redondeadas.
    auto* contenedor = cmbRol->view()->window();
    contenedor->setWindowFlags(Qt::Popup | Qt::FramelessWindowHint | Qt::NoDropShadowWindowHint);
    contenedor->setAttribute(Qt::WA_TranslucentBackground);

    flecha = new FlechaCombo(this);

    lblAviso = new QLabel(this);
    lblAviso->setObjectName("avisoRegistroB");
    lblAviso->setWordWrap(true);
    lblAviso->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    lblAviso->hide();

    btnRegistrar = new QPushButton("Registrarse", this);
    btnRegistrar->setObjectName("btnRegistrarseB");
    btnRegistrar->setCursor(Qt::PointingHandCursor);
    btnRegistrar->setDefault(true);

    connect(btnRegistrar, &QPushButton::clicked, this, &RegistroBeneficiarioWindow::intentar);
    for (auto* e : {txtNombre, txtApellido, txtIdentificador, txtCorreo, txtContrasena})
        connect(e, &QLineEdit::returnPressed, this, &RegistroBeneficiarioWindow::intentar);

    setTabOrder(txtNombre, txtApellido);
    setTabOrder(txtApellido, cmbRol);
    setTabOrder(cmbRol, txtIdentificador);
    setTabOrder(txtIdentificador, txtCorreo);
    setTabOrder(txtCorreo, txtContrasena);
    setTabOrder(txtContrasena, btnRegistrar);
    resize(1100, 780);
}

void RegistroBeneficiarioWindow::mostrarAviso(const QString& texto) {
    lblAviso->setText(texto);
    lblAviso->setVisible(!texto.isEmpty());
}

void RegistroBeneficiarioWindow::limpiarCampos() {
    for (auto* e : {txtNombre, txtApellido, txtIdentificador, txtCorreo, txtContrasena}) e->clear();
    cmbRol->setCurrentIndex(-1);
    mostrarAviso(QString());
}

void RegistroBeneficiarioWindow::intentar() {
    const QString nombre = txtNombre->text().trimmed(), apellido = txtApellido->text().trimmed();
    const QString id = txtIdentificador->text().trimmed(), correo = txtCorreo->text().trimmed();
    if (nombre.isEmpty() || apellido.isEmpty() || cmbRol->currentIndex() < 0 || id.isEmpty() || correo.isEmpty() ||
        txtContrasena->text().isEmpty()) {
        mostrarAviso("Completa todos los campos para continuar.");
        return;
    }
    if (txtContrasena->text().size() != 8) {
        mostrarAviso("La contraseña debe tener exactamente 8 caracteres.");
        return;
    }
    mostrarAviso(QString());
    emit registrarseRequested(nombre, apellido, cmbRol->currentText(), id, correo, txtContrasena->text());
}

void RegistroBeneficiarioWindow::resizeEvent(QResizeEvent* e) {
    QWidget::resizeEvent(e);
    aplicarEscala();
}

void RegistroBeneficiarioWindow::aplicarEscala() {
    const double s = qMin(width() / 1440.0, height() / 1024.0);
    escala = s;
    ox = (width() - 1440 * s) / 2;
    oy = (height() - 1024 * s) / 2;
    auto px = [&](double v) { return qMax(1, qRound(v * s)); };

    auto R = [&](QWidget* w, double x, double y, double ancho, double alto) {
        w->setGeometry(qRound(ox + x * s), qRound(oy + y * s), qRound(ancho * s), qRound(alto * s));
    };
    auto F = [&](QWidget* w, double tam, QFont::Weight peso, double espaciado) {
        QFont f = w->font();
        f.setFamily("Poppins");   // si no está instalada, Qt usa la fuente por defecto
        f.setPixelSize(px(tam));
        f.setWeight(peso);
        f.setLetterSpacing(QFont::AbsoluteSpacing, espaciado * s);
        w->setFont(f);
    };

    // Estilos (los tamaños que dependen de la escala se calculan aquí). Van en esta ventana para no depender del .qss global.
    // Deben aplicarse ANTES de las fuentes: al cambiar la hoja de estilos Qt reinicia las fuentes.
    setStyleSheet(QString(R"(
        #logoRegistro { background: #DCE1EE; border-radius: %1px; }
        #lblTituloRegistroB { color: #DCE1EE; background: transparent; }
        #lblSubtituloRegistroB { color: #D9F2DE; background: transparent; }
        #tarjetaFormRegistro { background: #DCE1EE; border-radius: %2px; }
        #lblCampoRegistroB { color: #13004B; background: transparent; }
        #avisoRegistroB { color: #FDE89D; background: transparent; }
        QLineEdit#campoRegistro, QComboBox#campoRol {
            background: #DCE1EE; color: #13004B; border: 1px solid #49454F; border-radius: %3px;
            padding: 0 %4px; font-size: %5px; selection-background-color: #C6D5EE; selection-color: #13004B;
        }
        QLineEdit#campoRegistro:focus, QComboBox#campoRol:focus { border: 2px solid #13004B; }
        QComboBox#campoRol { combobox-popup: 0; padding-right: %6px; }
        QComboBox#campoRol::drop-down { border: none; width: 0px; }
        QComboBox#campoRol::down-arrow { image: none; width: 0px; }
        QComboBox QFrame { background: transparent; border: none; }
        QAbstractItemView#listaRol {
            background: #C6D5EE; color: #49454F; border: 1px solid #49454F; border-radius: %3px;
            outline: 0; padding: 0; font-size: %5px;
        }
        QAbstractItemView#listaRol::item { min-height: %7px; padding-left: %4px; }
        QAbstractItemView#listaRol::item:hover, QAbstractItemView#listaRol::item:selected {
            background: #B4C8E8; color: #13004B;
        }
        QPushButton#btnRegistrarseB { background: #FFE76A; color: #13004B; border: none; border-radius: %8px; padding: 0; font-size: %9px; font-weight: 700; }
        QPushButton#btnRegistrarseB:hover { background: #FFEE92; }
        QPushButton#btnRegistrarseB:pressed { background: #F2D94F; }
    )")
                      .arg(px(29)).arg(px(32)).arg(px(11)).arg(px(16)).arg(px(20)).arg(px(60)).arg(px(44)).arg(px(26)).arg(px(25)));


    R(logoTarjeta, 48, 48, 166, 88);
    R(logo, 58, 40, 149, 105);
    if (!logoImagen.isNull())
        logo->setPixmap(logoImagen.scaled(logo->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));

    R(lblTitulo, 746, 50, 522, 120);
    F(lblTitulo, 45, QFont::Bold, 3.15);
    R(lblSubtitulo, 744, 180, 570, 60);
    F(lblSubtitulo, 20, QFont::Medium, 1.4);
    R(tarjetaForm, 744, 257, 589, 636);

    // etiquetas
    const double yl[] = {296, 390, 484, 579, 677, 771};
    QLabel* ls[] = {lblNombre, lblApellido, lblRol, lblIdentificador, lblCorreo, lblContrasena};
    for (int i = 0; i < 6; ++i) {
        R(ls[i], 784, yl[i], 440, 30);
        F(ls[i], 20, QFont::Bold, 1.4);
    }
    // campos
    R(txtNombre, 784, 328, 511, 46);
    R(txtApellido, 784, 422, 511, 46);
    R(cmbRol, 783, 512, 512, 46);
    R(txtIdentificador, 784, 611, 511, 46);
    R(txtCorreo, 784, 709, 511, 46);
    R(txtContrasena, 783, 803, 512, 46);
    for (auto* e : {txtNombre, txtApellido, txtIdentificador, txtCorreo, txtContrasena}) F(e, 20, QFont::Medium, 1.4);
    F(cmbRol, 20, QFont::Medium, 1.4);
    F(cmbRol->view(), 20, QFont::Medium, 1.4);
    R(flecha, 1255, 523, 26, 20);

    R(lblAviso, 744, 913, 320, 60);
    F(lblAviso, 18, QFont::Medium, 1.0);
    R(btnRegistrar, 1085, 913, 248, 60);
    F(btnRegistrar, 25, QFont::Bold, 1.75);

    update();
}

void RegistroBeneficiarioWindow::paintEvent(QPaintEvent*) {
    QPainter p(this);
    p.setRenderHints(QPainter::Antialiasing | QPainter::SmoothPixmapTransform);
    p.fillRect(rect(), QColor("#DCE1EE"));

    // Foto a la izquierda (recorte tipo "cover")
    const QRect zonaFoto(0, 0, qRound(ox + 643 * escala), height());
    p.setClipRect(zonaFoto);
    if (foto.isNull()) {
        p.fillRect(zonaFoto, QColor("#4A5A45"));   // respaldo si falta la imagen
    } else {
        const QPixmap f = foto.scaled(zonaFoto.size(), Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation);
        p.drawPixmap((zonaFoto.width() - f.width()) / 2, (zonaFoto.height() - f.height()) / 2, f);
    }
    p.setClipping(false);

    // Tres paneles redondeados superpuestos: claro, azul y morado
    const double arriba = oy > 1 ? -40 : oy;
    const double abajo = oy > 1 ? height() + 40 : oy + 1022 * escala;
    const double r = 32 * escala;
    auto panel = [&](double x, double ancho, const QColor& c) {
        p.setPen(Qt::NoPen);
        p.setBrush(c);
        p.drawRoundedRect(QRectF(ox + x * escala, arriba, ancho * escala, abajo - arriba), r, r);
    };
    panel(585, 796, QColor("#DCE1EE"));
    panel(601, 780, QColor("#7B8DDF"));
    panel(643, 829 + (width() - (ox + 1440 * escala)) / escala + 40, QColor("#13004B"));
}