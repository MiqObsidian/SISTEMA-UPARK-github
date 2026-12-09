#include "LoginWindow.h"
#include "UiUtils.h"

#include <QGraphicsDropShadowEffect>
#include <QInputDialog>
#include <QLineEdit>
#include <QPainter>
#include <QPainterPath>
#include <QPaintEvent>

namespace {
// Icono de ojo (abierto / tachado) dibujado en código para no depender de archivos externos.
QIcon iconoOjo(bool tachado) {
    QPixmap px(44, 44);
    px.fill(Qt::transparent);
    QPainter p(&px);
    p.setRenderHint(QPainter::Antialiasing);
    QPen lapiz(QColor("#59657C"), 2.4);
    lapiz.setCapStyle(Qt::RoundCap);
    p.setPen(lapiz);
    QPainterPath ojo;
    ojo.moveTo(5, 22);
    ojo.quadTo(22, 5, 39, 22);
    ojo.quadTo(22, 39, 5, 22);
    p.drawPath(ojo);
    p.drawEllipse(QPointF(22, 22), 5.5, 5.5);
    if (tachado) p.drawLine(9, 36, 35, 8);
    return QIcon(px);
}
}  // namespace

LoginWindow::LoginWindow(QWidget* parent) : QWidget(parent) {
    setObjectName("fondoGeneral");
    setAttribute(Qt::WA_StyledBackground, true);
    setWindowTitle("UPARK - Inicio de sesión");
    fondo = QPixmap(":/img/fondo_login.png");

    auto* raiz = new QVBoxLayout(this);
    raiz->setContentsMargins(24, 24, 24, 24);
    raiz->addStretch();

    auto* columna = new QVBoxLayout;
    columna->setSpacing(24);
    auto* tarjeta = new QFrame;
    tarjeta->setObjectName("tarjetaLogin");
    tarjeta->setFixedWidth(560);
    auto* sombra = new QGraphicsDropShadowEffect(tarjeta);
    sombra->setBlurRadius(24);
    sombra->setOffset(0, 8);
    sombra->setColor(QColor(9, 25, 85, 28));
    tarjeta->setGraphicsEffect(sombra);

    auto* v = new QVBoxLayout(tarjeta);
    v->setContentsMargins(40, 32, 40, 40);
    v->setSpacing(20);

    auto* logo = ui::label("UPARK", "lblLogoLogin");
    const QPixmap px(":/img/logo_login.png");
    const QPixmap px2(":/img/logo.png");
    if (!px.isNull()) logo->setPixmap(px.scaled(203, 71, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    else if (!px2.isNull()) logo->setPixmap(px2.scaled(203, 71, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    logo->setAlignment(Qt::AlignCenter);
    logo->setMinimumHeight(80);
    v->addWidget(logo);

    auto* titulo = ui::label("Inicio de sesión", "lblTituloLogin");
    titulo->setAlignment(Qt::AlignCenter);
    auto* sub = ui::label("Ingresa tus credenciales para acceder al sistema", "lblSubtituloLogin");
    sub->setAlignment(Qt::AlignCenter);
    v->addWidget(titulo);
    v->addWidget(sub);
    v->addSpacing(4);

    v->addWidget(ui::label("Nombre de usuario", "lblCampoLogin"));
    txtUsuario = new QLineEdit;
    txtUsuario->setObjectName("txtUsuario");
    txtUsuario->setMaxLength(20);   // CuentaPerfil.Usuario es VARCHAR(20)
    v->addWidget(txtUsuario);

    v->addWidget(ui::label("Contraseña", "lblCampoLogin"));
    txtContrasena = new QLineEdit;
    txtContrasena->setObjectName("txtContrasena");
    txtContrasena->setEchoMode(QLineEdit::Password);
    txtContrasena->setMaxLength(32);   // se valida "exactamente 8" para poder mostrar el mensaje
    txtContrasena->setTextMargins(0, 0, 44, 0);
    btnMostrar = new QPushButton;
    btnMostrar->setObjectName("btnMostrarContrasena");
    btnMostrar->setCheckable(true);
    btnMostrar->setCursor(Qt::PointingHandCursor);
    btnMostrar->setFocusPolicy(Qt::NoFocus);
    btnMostrar->setFixedSize(40, 40);
    btnMostrar->setIcon(iconoOjo(false));
    btnMostrar->setIconSize({22, 22});
    btnMostrar->setToolTip("Mostrar u ocultar contraseña");
    auto* hc = new QHBoxLayout(txtContrasena);
    hc->setContentsMargins(0, 0, 4, 0);
    hc->addStretch();
    hc->addWidget(btnMostrar);
    v->addWidget(txtContrasena);

    // Espacio reservado para los avisos: el formulario no se mueve cuando aparece un mensaje.
    lblAviso = ui::label(QString(), "avisoLogin");
    lblAviso->setWordWrap(true);
    lblAviso->setProperty("tipo", "vacio");
    lblAviso->setMinimumHeight(68);
    lblAviso->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    v->addWidget(lblAviso);

    btnIniciar = ui::button("Iniciar sesión", "btnIniciarSesion", "primario");
    btnIniciar->setMinimumHeight(48);
    btnIniciar->setDefault(true);
    v->addWidget(btnIniciar);

    auto* btnSolicitarSalida = ui::button("Beneficiario: solicitar salida", "btnSolicitarSalida", "neutro");
    v->addWidget(btnSolicitarSalida);

    columna->addWidget(tarjeta, 0, Qt::AlignHCenter);
    auto* pie = ui::label("Sistema de Gestión y Control de Acceso Vehicular | UPIICSA", "lblPieLogin");
    pie->setAlignment(Qt::AlignCenter);
    columna->addWidget(pie);
    raiz->addLayout(columna);
    raiz->addStretch();

    connect(btnIniciar, &QPushButton::clicked, this, &LoginWindow::intentar);
    connect(btnSolicitarSalida, &QPushButton::clicked, this, [this] {
        bool aceptado = false;
        const QString identificador = QInputDialog::getText(
            this, "Solicitar salida", "Ingresa tu boleta o número de empleado:",
            QLineEdit::Normal, QString(), &aceptado).trimmed();
        if (aceptado && !identificador.isEmpty())
            emit solicitarSalidaRequested(identificador);
    });
    connect(txtUsuario, &QLineEdit::returnPressed, this, &LoginWindow::intentar);
    connect(txtContrasena, &QLineEdit::returnPressed, this, &LoginWindow::intentar);
    connect(btnMostrar, &QPushButton::toggled, this, [this](bool ver) {
        txtContrasena->setEchoMode(ver ? QLineEdit::Normal : QLineEdit::Password);
        btnMostrar->setIcon(iconoOjo(ver));
    });
    resize(1100, 720);
}

void LoginWindow::intentar() {
    const QString usuario = txtUsuario->text().trimmed();
    const QString clave = txtContrasena->text();
    if (usuario.isEmpty() || clave.isEmpty()) {
        mostrarAviso("Todos los campos son obligatorios");
        return;
    }
    if (clave.size() != 8) {
        mostrarAviso("La contraseña debe tener exactamente 8 caracteres");
        return;
    }
    limpiarAviso();
    emit loginRequested(usuario, clave);
}

void LoginWindow::mostrarAviso(const QString& texto, const QString& tipo) {
    lblAviso->setText(texto);
    lblAviso->setProperty("tipo", texto.isEmpty() ? "vacio" : tipo);
    ui::repolish(lblAviso);
}

void LoginWindow::limpiarAviso() { mostrarAviso(QString()); }

void LoginWindow::bloquear(const QString& texto) {
    mostrarAviso(texto);
    for (QWidget* w : {static_cast<QWidget*>(txtUsuario), static_cast<QWidget*>(txtContrasena),
                       static_cast<QWidget*>(btnIniciar)})
        w->setEnabled(false);
    btnMostrar->setEnabled(false);
}

void LoginWindow::desbloquear() {
    for (QWidget* w : {static_cast<QWidget*>(txtUsuario), static_cast<QWidget*>(txtContrasena),
                       static_cast<QWidget*>(btnIniciar)})
        w->setEnabled(true);
    btnMostrar->setEnabled(true);
    limpiarAviso();
}

void LoginWindow::limpiarCampos() {
    txtUsuario->clear();
    txtContrasena->clear();
    btnMostrar->setChecked(false);
    txtUsuario->setFocus();
}

void LoginWindow::paintEvent(QPaintEvent*) {
    QPainter p(this);
    p.setRenderHint(QPainter::SmoothPixmapTransform);
    p.fillRect(rect(), QColor("#C9D1E5"));   // respaldo si falta la imagen
    if (fondo.isNull()) return;
    const QPixmap s = fondo.scaled(size(), Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation);
    p.drawPixmap((width() - s.width()) / 2, (height() - s.height()) / 2, s);
    p.fillRect(rect(), QColor(0, 0, 0, 40));   // oscurece un poco para que el texto blanco se lea
}