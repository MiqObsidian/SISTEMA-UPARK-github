#include "BaseWindow.h"
#include "UiUtils.h"

#include <QButtonGroup>
#include <QHBoxLayout>
#include <QGuiApplication>
#include <QEvent>
#include <QScreen>
#include <QTimer>
#include <QPropertyAnimation>
#include <QScrollArea>
#include <QStackedWidget>
#include <QStatusBar>
#include <QPainter>
#include <QPixmap>

namespace { constexpr int kAnchoMenu = 190; }

BaseWindow::BaseWindow(QWidget* parent) : QMainWindow(parent) {
    auto* central = new QWidget;
    central->setObjectName("fondoGeneral");
    auto* raiz = new QVBoxLayout(central);
    raiz->setContentsMargins(0, 0, 0, 0);
    raiz->setSpacing(0);

    // --- Barra superior ---
    auto* barra = new QFrame;
    barra->setObjectName("barraUsuario");
    barra->setFixedHeight(96);
    auto* hb = new QHBoxLayout(barra);
    hb->setContentsMargins(25, 12, 16, 12);
    hb->setSpacing(30);
    auto* lblLogo = ui::label("UPARK", "lblLogo");
    const QPixmap logo(":/img/logo.png");
    if (!logo.isNull())
        lblLogo->setPixmap(logo.scaled(150, 72, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    lblUsuario = ui::label("Nombre del usuario", "lblUsuario");
    lblUsuario->setFixedHeight(48);
    auto* btnCerrar = ui::button("Cerrar sesión", "btnCerrarSesion");
    hb->addWidget(lblLogo);
    hb->addStretch();
    hb->addWidget(lblUsuario);
    const QIcon iconoSalir(":/img/icon_cerrar_sesion.png");
    if (!iconoSalir.isNull()) btnCerrar->setIcon(iconoSalir);
    hb->addWidget(btnCerrar);
    connect(btnCerrar, &QPushButton::clicked, this, &BaseWindow::cerrarSesionRequested);
    raiz->addWidget(barra);

    // --- Cuerpo ---
    auto* cuerpo = new QHBoxLayout;
    cuerpo->setContentsMargins(16, 24, 16, 0);   // el margen inferior va dentro de cada página
    cuerpo->setSpacing(20);

    panelLateral = new QFrame;
    panelLateral->setObjectName("panelLateral");
    panelLateral->setMinimumWidth(56);
    panelLateral->setMaximumWidth(kAnchoMenu);
    layoutMenu = new QVBoxLayout(panelLateral);
    layoutMenu->setContentsMargins(0, 0, 0, 0);
    layoutMenu->setSpacing(0);
    auto* btnMenu = ui::button("☰", "btnMenu");
    btnMenu->setToolTip("Mostrar u ocultar menú");
    layoutMenu->addWidget(btnMenu, 0, Qt::AlignLeft);
    layoutMenu->addStretch();
    connect(btnMenu, &QPushButton::clicked, this, &BaseWindow::alternarMenu);

    grupoMenu = new QButtonGroup(this);
    stackPaginas = new QStackedWidget;
    connect(grupoMenu, &QButtonGroup::idClicked, this, &BaseWindow::mostrarPagina);

    cuerpo->addWidget(panelLateral);
    cuerpo->addWidget(stackPaginas, 1);
    raiz->addLayout(cuerpo, 1);

    setCentralWidget(central);
    centralWidget_ = central;
    central->installEventFilter(this);

    // Avisos y modales dentro de la ventana
    toast = ui::label(QString(), "toast", central);
    toast->setWordWrap(true);
    toast->hide();
    temporizadorToast = new QTimer(this);
    temporizadorToast->setSingleShot(true);
    connect(temporizadorToast, &QTimer::timeout, toast, &QLabel::hide);
    modal = new ModalOverlay(central);
    connect(modal, &ModalOverlay::elegido, this, [this](int i) {
        auto cb = std::move(callbackModal);
        callbackModal = nullptr;
        if (cb) cb(i);
    });

    // Tamaño adaptado a la pantalla (1366x768 … 1920x1080): nunca más grande que el área disponible.
    const QRect area = QGuiApplication::primaryScreen()->availableGeometry();
    resize(qMin(1440, area.width() - 40), qMin(960, area.height() - 40));
    setMinimumSize(qMin(980, area.width() - 40), qMin(600, area.height() - 40));
}

int BaseWindow::agregarPagina(const QString& titulo, const QString& icono, QWidget* pagina) {
    const int indice = stackPaginas->count();
    auto* scroll = new QScrollArea;   // evita que el contenido se corte en pantallas chicas
    scroll->setObjectName("areaPagina");
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);
    scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    // Margen inferior/derecho dentro del área desplazable: la tarjeta nunca queda cortada.
    auto* contenedor = new QWidget;
    contenedor->setObjectName("contenedorPagina");
    auto* lc = new QVBoxLayout(contenedor);
    lc->setContentsMargins(0, 0, 4, 24);
    lc->addWidget(pagina);
    scroll->setWidget(contenedor);
    stackPaginas->addWidget(scroll);

    auto* btn = ui::button(titulo, "btnNav");
    btn->setCheckable(true);
        // Ícono normal + ícono blanco cuando la opción está seleccionada (botón checked).
    QIcon iconoNav;
    const QString rutaNormal = ":/img/" + icono + ".png";
    iconoNav.addFile(rutaNormal, QSize(), QIcon::Normal, QIcon::Off);
    // Usa tu ícono blanco si existe (<nombre>_blanco.png); si no, tiñe el normal de blanco.
    const QString rutaBlanco = ":/img/" + icono + "_blanco.png";
    QPixmap blanco(rutaBlanco);
    if (blanco.isNull()) {
        blanco = QPixmap(rutaNormal);
        if (!blanco.isNull()) {
            QPainter p(&blanco);
            p.setCompositionMode(QPainter::CompositionMode_SourceIn);
            p.fillRect(blanco.rect(), Qt::white);
        }
    }
    if (!blanco.isNull()) {
        iconoNav.addPixmap(blanco, QIcon::Normal, QIcon::On);
        iconoNav.addPixmap(blanco, QIcon::Active, QIcon::On);
    }
    
    btn->setIcon(iconoNav);
    btn->setIconSize({22, 22});
    btn->setToolTip(titulo);
    btn->setProperty("titulo", titulo);
    grupoMenu->addButton(btn, indice);
    layoutMenu->insertWidget(layoutMenu->count() - 1, btn);
    if (indice == 0) btn->setChecked(true);
    return indice;
}

void BaseWindow::mostrarPagina(int indice) {
    if (auto* btn = grupoMenu->button(indice)) btn->setChecked(true);
    stackPaginas->setCurrentIndex(indice);
    emit paginaCambiada(indice);
}

void BaseWindow::alternarMenu() {
    menuColapsado = !menuColapsado;
    for (auto* b : grupoMenu->buttons()) {
        const QString titulo = b->property("titulo").toString();
        b->setText(menuColapsado ? (b->icon().isNull() ? titulo.left(1) : QString()) : titulo);
    }
    auto* anim = new QPropertyAnimation(panelLateral, "maximumWidth", this);
    anim->setDuration(180);
    anim->setStartValue(panelLateral->width());
    anim->setEndValue(menuColapsado ? 56 : kAnchoMenu);
    anim->start(QAbstractAnimation::DeleteWhenStopped);
}

void BaseWindow::setNombreUsuario(const QString& nombre) { lblUsuario->setText(nombre); }

void BaseWindow::mostrarMensaje(const QString& texto, bool esError) {
    mostrarAviso(texto, esError ? "error" : "exito");
}

void BaseWindow::mostrarAviso(const QString& texto, const QString& tipo) {
    toast->setText(texto);
    toast->setProperty("tipo", tipo);
    ui::repolish(toast);
    reposicionarToast();
    toast->show();
    toast->raise();
    temporizadorToast->start(tipo == "error" ? 6000 : 4000);
}

void BaseWindow::reposicionarToast() {
    const int ancho = qMin(420, centralWidget_->width() - 32);
    toast->setFixedWidth(ancho);
    toast->adjustSize();
    toast->move(centralWidget_->width() - ancho - 24, 96 + 16);
}

void BaseWindow::mostrarModal(const ModalSpec& spec, std::function<void(int)> alElegir) {
    callbackModal = std::move(alElegir);
    modal->mostrar(spec);
}

BaseWindow* BaseWindow::de(QWidget* w) { return qobject_cast<BaseWindow*>(w ? w->window() : nullptr); }

int BaseWindow::cantidadPaginas() const { return stackPaginas->count(); }

bool BaseWindow::eventFilter(QObject* o, QEvent* e) {
    if (o == centralWidget_ && e->type() == QEvent::Resize) {
        if (modal) modal->setGeometry(centralWidget_->rect());
        if (toast && toast->isVisible()) reposicionarToast();
    }
    return QMainWindow::eventFilter(o, e);
}
