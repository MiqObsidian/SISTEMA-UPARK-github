#include "BienvenidaWindow.h"
#include "UiUtils.h"

#include <QFrame>
#include <QLabel>
#include <QPainter>
#include <QPainterPath>
#include <QPushButton>

// Líneas y puntos decorativos que van sobre las esquinas de las tarjetas (en coordenadas del lienzo de Figma).
class Acentos : public QWidget {
public:
    explicit Acentos(QWidget* parent) : QWidget(parent) {
        setAttribute(Qt::WA_TransparentForMouseEvents);
    }
    double ox = 0, oy = 0, s = 1;

protected:
    void paintEvent(QPaintEvent*) override {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);
        p.translate(ox, oy);
        p.scale(s, s);

        const QColor verde("#20D68F"), azul("#1556B5");
        QPen lapiz(verde, 4);
        lapiz.setCapStyle(Qt::RoundCap);

        // Tarjeta verde: borde izquierdo + esquina inferior + tramo inferior, con punto arriba.
        QPainterPath a;
        a.moveTo(171, 614);
        a.lineTo(171, 871);
        a.arcTo(QRectF(171, 839, 64, 64), 180, 90);
        a.lineTo(418, 903);
        p.setPen(lapiz);
        p.setBrush(Qt::NoBrush);
        p.drawPath(a);
        p.setPen(Qt::NoPen);
        p.setBrush(verde);
        p.drawEllipse(QPointF(170, 615), 11, 11);

        // Tarjeta morada: tramo superior + esquina + borde derecho, con punto abajo.
        lapiz.setColor(azul);
        QPainterPath b;
        b.moveTo(1031, 574);
        b.lineTo(1244, 574);
        b.arcTo(QRectF(1212, 574, 64, 64), 90, -90);
        b.lineTo(1276, 858);
        p.setPen(lapiz);
        p.setBrush(Qt::NoBrush);
        p.drawPath(b);
        p.setPen(Qt::NoPen);
        p.setBrush(azul);
        p.drawEllipse(QPointF(1276, 860), 11, 11);
    }
};

namespace {
QLabel* texto(QWidget* padre, const QString& t, const char* nombre, Qt::Alignment al) {
    auto* l = new QLabel(t, padre);
    l->setObjectName(nombre);
    l->setWordWrap(true);
    l->setAlignment(al);
    return l;
}
}  // namespace

BienvenidaWindow::BienvenidaWindow(QWidget* parent) : QWidget(parent) {
    setObjectName("bienvenida");
    setWindowTitle("UPARK");
    setMinimumSize(720, 520);

    // Estilos propios de esta pantalla (así no dependen de que styles.qss los cargue).
    setStyleSheet(R"(
        #logoBienvenida { background: #DCE1EE; }
        #cajaBienvenida { background: rgba(9, 25, 85, 117); }
        #lblTituloBienvenida { color: #FFFFFF; background: transparent; }
        #lblTextoBienvenida { color: #D9F2DE; background: transparent; }
        #tarjetaBienvIniciar { background: #1A8F65; }
        #tarjetaBienvRegistro { background: #13004B; }
        #lblTarjetaBienv { color: #D9F2DE; background: transparent; }
        QPushButton#btnBienvenida { background: #FDE96B; color: #13004B; border: none; padding: 0; }
        QPushButton#btnBienvenida:hover { background: #FFF08A; }
        QPushButton#btnBienvenida:pressed { background: #F2D94F; }
    )");

    fondo = QPixmap(":/img/fondo_bienvenida.jpg");
    logoImagen = QPixmap(":/img/logo_bienvenida.png");

    logoTarjeta = new QFrame(this);
    logoTarjeta->setObjectName("logoBienvenida");
    logo = new QLabel(this);
    logo->setAlignment(Qt::AlignCenter);

    lblTitulo = texto(this, "¡Bienvenido!", "lblTituloBienvenida", Qt::AlignLeft | Qt::AlignVCenter);
    lblTitulo->setWordWrap(false);

    cajaTexto = new QFrame(this);
    cajaTexto->setObjectName("cajaBienvenida");
    lblTexto = texto(this,
                     "Gestiona tus accesos y lugares en el estacionamiento de forma ágil y segura.\n"
                     "Elige cómo quieres comenzar hoy.",
                     "lblTextoBienvenida", Qt::AlignLeft | Qt::AlignTop);

    tarjetaIniciar = new QFrame(this);
    tarjetaIniciar->setObjectName("tarjetaBienvIniciar");
    tarjetaRegistro = new QFrame(this);
    tarjetaRegistro->setObjectName("tarjetaBienvRegistro");

    lblActivo = texto(this, "El sistema de estacionamiento de UPIICSA está activo.", "lblTarjetaBienv",
                      Qt::AlignHCenter | Qt::AlignTop);
    lblContinuamos = texto(this, "¿Continuamos donde lo dejamos?", "lblTarjetaBienv", Qt::AlignHCenter | Qt::AlignTop);
    lblPrimeraVez = texto(this, "¿Primera vez usando el sistema?", "lblTarjetaBienv", Qt::AlignHCenter | Qt::AlignTop);
    lblRegistra = texto(this, "Registra tu perfil en UPARK y administra tus accesos desde un solo lugar.",
                        "lblTarjetaBienv", Qt::AlignHCenter | Qt::AlignTop);

    btnIniciar = ui::button("Iniciar Sesión", "btnBienvenida");
    btnIniciar->setParent(this);
    btnIniciar->setCursor(Qt::PointingHandCursor);
    btnRegistrar = ui::button("Registrarse", "btnBienvenida");
    btnRegistrar->setParent(this);
    btnRegistrar->setCursor(Qt::PointingHandCursor);

    acentos = new Acentos(this);
    acentos->raise();
    btnIniciar->raise();
    btnRegistrar->raise();

    connect(btnIniciar, &QPushButton::clicked, this, &BienvenidaWindow::iniciarSesionRequested);
    connect(btnRegistrar, &QPushButton::clicked, this, &BienvenidaWindow::registrarseRequested);
    resize(1100, 780);
}

void BienvenidaWindow::resizeEvent(QResizeEvent* e) {
    QWidget::resizeEvent(e);
    aplicarEscala();
}

void BienvenidaWindow::aplicarEscala() {
    const double s = qMin(width() / 1440.0, height() / 1024.0);
    escala = s;
    ox = (width() - 1440 * s) / 2;
    oy = (height() - 1024 * s) / 2;

    auto R = [&](QWidget* w, double x, double y, double ancho, double alto) {
        w->setGeometry(qRound(ox + x * s), qRound(oy + y * s), qRound(ancho * s), qRound(alto * s));
    };
    auto F = [&](QWidget* w, double px, QFont::Weight peso, double espaciado) {
        QFont f = w->font();
        f.setFamily("Poppins");               // si no está instalada, Qt usa la fuente por defecto
        f.setPixelSize(qMax(1, qRound(px * s)));
        f.setWeight(peso);
        f.setLetterSpacing(QFont::AbsoluteSpacing, espaciado * s);
        w->setFont(f);
    };
    auto radio = [&](QWidget* w, double r) {   // el radio de las esquinas también escala
        w->setStyleSheet(QString("#%1 { border-radius: %2px; }").arg(w->objectName()).arg(qRound(r * s)));
    };

    R(this->logoTarjeta, 121, 58, 166, 88);
    radio(logoTarjeta, 29);
    R(logo, 131, 50, 149, 105);
    if (!logoImagen.isNull())
        logo->setPixmap(logoImagen.scaled(logo->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));

    R(lblTitulo, 121, 213, 700, 126);
    F(lblTitulo, 80, QFont::Bold, 5.6);
    R(cajaTexto, 129, 339, 676, 168);
    radio(cajaTexto, 29);
    R(lblTexto, 153, 365, 721, 117);
    F(lblTexto, 27, QFont::Medium, 1.89);

    R(tarjetaIniciar, 171, 574, 471, 329);
    radio(tarjetaIniciar, 32);
    R(tarjetaRegistro, 805, 574, 471, 329);
    radio(tarjetaRegistro, 32);

    R(lblActivo, 227, 619, 361, 56);
    R(lblContinuamos, 227, 688, 361, 64);
    R(lblPrimeraVez, 847, 613, 387, 25);
    R(lblRegistra, 858, 655, 361, 100);
    F(lblActivo, 20, QFont::Medium, 1.4);
    F(lblRegistra, 20, QFont::Medium, 1.4);
    F(lblContinuamos, 20, QFont::Bold, 1.4);
    F(lblPrimeraVez, 20, QFont::Bold, 1.4);

    R(btnIniciar, 261, 768, 305, 75);
    R(btnRegistrar, 886, 768, 305, 75);
    for (auto* b : {btnIniciar, btnRegistrar}) {
        F(b, 25, QFont::Bold, 1.75);
        // el QSS global de botones fija tamaño y grosor, por eso se escalan aquí junto con el radio
        b->setStyleSheet(QString("QPushButton#btnBienvenida { border-radius: %1px; font-size: %2px; font-weight: 700; }")
                             .arg(qRound(34 * s)).arg(qMax(1, qRound(25 * s))));
    }

    acentos->setGeometry(rect());
    acentos->ox = ox;
    acentos->oy = oy;
    acentos->s = s;
    acentos->raise();
    btnIniciar->raise();
    btnRegistrar->raise();
    update();
}

void BienvenidaWindow::paintEvent(QPaintEvent*) {
    QPainter p(this);
    p.setRenderHints(QPainter::Antialiasing | QPainter::SmoothPixmapTransform);
    p.fillRect(rect(), QColor("#DCE1EE"));

    // Franja azul detrás de las tarjetas
    p.setPen(Qt::NoPen);
    p.setBrush(QColor("#7B8DDF"));
    p.drawRoundedRect(QRectF(-10, oy + 482 * escala, width() + 20, 199 * escala), 32 * escala, 32 * escala);

    // Foto (a lo ancho de la ventana, recortada tipo "cover")
    const QRect zona(0, 0, width(), qRound(oy + 612 * escala));
    p.setClipRect(zona);
    if (fondo.isNull()) {
        p.fillRect(zona, QColor("#4A5A45"));   // respaldo si falta la imagen
    } else {
        const QPixmap f = fondo.scaled(zona.size(), Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation);
        p.drawPixmap(zona.x() + (zona.width() - f.width()) / 2, zona.bottom() + 1 - f.height(), f);   // alineada abajo, como en Figma
    }
}