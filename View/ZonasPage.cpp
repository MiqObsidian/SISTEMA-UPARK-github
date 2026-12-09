#include "ZonasPage.h"
#include "UiUtils.h"

#include <QButtonGroup>
#include <QGridLayout>
#include <QMap>
#include <QScrollArea>
#include <QShowEvent>

namespace {
const QStringList kZonas = {"Ingeniería", "Graduados", "Sociales", "Pesados"};

QString claveEstado(EstadoCajon e) {
    switch (e) {
        case EstadoCajon::Disponible: return "disponible";
        case EstadoCajon::Ocupado: return "ocupado";
        case EstadoCajon::Reservado: return "reservado";
        case EstadoCajon::FueraDeServicio: return "fuera";
    }
    return {};
}

QString textoEstado(EstadoCajon e) {
    switch (e) {
        case EstadoCajon::Disponible: return "Disponible";
        case EstadoCajon::Ocupado: return "Ocupado";
        case EstadoCajon::Reservado: return "Reservado (discapacidad)";
        case EstadoCajon::FueraDeServicio: return "Fuera de servicio";
    }
    return {};
}

QString textoCajon(const CajonView& c) {
    return c.registrado ? textoEstado(c.estado) : "Sin registrar";
}
}  // namespace

ZonasPage::ZonasPage(QWidget* parent) : QWidget(parent) {
    auto* raiz = new QVBoxLayout(this);
    raiz->setContentsMargins(0, 0, 0, 0);
    auto* tarjeta = new QFrame;
    tarjeta->setObjectName("tarjetaBlanca");
    raiz->addWidget(tarjeta);
    auto* v = new QVBoxLayout(tarjeta);
    v->setContentsMargins(32, 28, 32, 28);
    v->setSpacing(16);

    v->addWidget(ui::label("Gestión de zonas", "lblTituloZonas"));
    v->addWidget(ui::label("Administración y distribución de los espacios del estacionamiento.", "lblSubtitulo"));

    // Selector de zona
    selectorZonas = new QHBoxLayout;
    grupoZonas = new QButtonGroup(this);
    v->addLayout(selectorZonas);

    // Estadísticas
    auto* estadisticas = new QHBoxLayout;
    estadisticas->setSpacing(16);
    auto stat = [estadisticas](const QString& letra, const QString& titulo, const char* tono) {
        auto* f = new QFrame;
        f->setObjectName("tarjetaStat");
        auto* h = new QHBoxLayout(f);
        h->setContentsMargins(16, 12, 16, 12);
        h->setSpacing(14);
        auto* icono = ui::label(letra, "lblStatIcono");
        icono->setProperty("tono", tono);
        icono->setAlignment(Qt::AlignCenter);
        icono->setFixedSize(42, 42);
        auto* col = new QVBoxLayout;
        col->setSpacing(2);
        col->addWidget(ui::label(titulo, "lblStatTitulo"));
        auto* valor = ui::label("0", "lblStatValor");
        col->addWidget(valor);
        h->addWidget(icono);
        h->addLayout(col, 1);
        estadisticas->addWidget(f, 1);
        return valor;
    };
    lblTotal = stat("P", "Cajones registrados", "azul");
    lblDisponibles = stat("D", "Cajones disponibles", "verde");
    lblOcupados = stat("O", "Cajones ocupados", "azul");
    lblReservados = stat("X", "Cajones deshabilitados", "gris");
    v->addLayout(estadisticas);

    // Mapa + panel de detalle
    auto* medio = new QHBoxLayout;
    medio->setSpacing(20);
    auto* panelMapa = new QFrame;
    panelMapa->setObjectName("panelMapa");
    auto* vm = new QVBoxLayout(panelMapa);
    vm->setContentsMargins(16, 14, 16, 14);

    auto* cab = new QHBoxLayout;
    auto* titulos = new QVBoxLayout;
    titulos->addWidget(ui::label("Distribución del estacionamiento", "lblTituloPanel"));
    lblDescripcion = ui::label(QString(), "lblSubtitulo");
    titulos->addWidget(lblDescripcion);
    auto* btnMenos = ui::button("−", "btnZoom");
    lblZoom = ui::label("100 %", "lblZoom");
    auto* btnMas = ui::button("+", "btnZoom");
    cab->addLayout(titulos, 1);
    cab->addWidget(btnMenos);
    cab->addWidget(lblZoom);
    cab->addWidget(btnMas);
    vm->addLayout(cab);

    areaMapa = new QScrollArea;
    areaMapa->setObjectName("areaMapa");
    areaMapa->setWidgetResizable(true);
    areaMapa->setMinimumHeight(270);
    vm->addWidget(areaMapa, 1);

    auto* leyenda = new QHBoxLayout;
    leyenda->setSpacing(24);
    for (const auto& [texto, color] : {std::pair{"Disponible", "verde"}, {"Ocupado", "azul"},
                                       {"Deshabilitado", "gris"}, {"Sin registrar", "pendiente"}}) {
        auto* l = ui::label(QString("■ ") + texto, "lblLeyenda");
        l->setProperty("tono", color);
        leyenda->addWidget(l);
    }
    leyenda->addStretch();
    vm->addLayout(leyenda);
    medio->addWidget(panelMapa, 1);

    auto* panelCajon = new QFrame;
    panelCajon->setObjectName("panelCajon");
    panelCajon->setFixedWidth(272);
    auto* vc = new QVBoxLayout(panelCajon);
    vc->setContentsMargins(17, 16, 17, 17);
    vc->setSpacing(10);
    vc->addWidget(ui::label("Información del cajón", "lblTituloPanel"));
    vc->addWidget(ui::label("Detalle del espacio seleccionado", "lblSubtitulo"));
    auto* resumen = new QFrame;
    resumen->setObjectName("resumenSeleccion");
    auto* vr = new QVBoxLayout(resumen);
    vr->setContentsMargins(14, 8, 14, 8);
    vr->addWidget(ui::label("Número de cajón", "lblResumenTitulo"));
    lblNumero = ui::label("—", "lblNumeroCajon");
    vr->addWidget(lblNumero);
    vc->addWidget(resumen);

    auto fila = [vc](const QString& nombre) {
        auto* f = new QFrame;
        f->setObjectName("filaDetalle");
        auto* h = new QHBoxLayout(f);
        h->setContentsMargins(0, 6, 0, 8);
        h->addWidget(ui::label(nombre, "lblDetalleNombre"));
        auto* valor = ui::label("—", "lblDetalleValor");
        valor->setTextFormat(Qt::PlainText);
        h->addWidget(valor, 1, Qt::AlignRight);
        vc->addWidget(f);
        return valor;
    };
    lblZona = fila("Zona");
    lblEstado = fila("Estado actual");
    auto filaMultilinea = [vc](const QString& nombre) {
        auto* f = new QFrame;
        f->setObjectName("filaDetalle");
        auto* v = new QVBoxLayout(f);
        v->setContentsMargins(0, 6, 0, 8);
        v->setSpacing(3);
        v->addWidget(ui::label(nombre, "lblDetalleNombre"));
        auto* valor = ui::label("—", "lblDetalleValor");
        valor->setTextFormat(Qt::PlainText);
        valor->setWordWrap(true);
        v->addWidget(valor);
        vc->addWidget(f);
        return valor;
    };
    lblBeneficiario = filaMultilinea("Beneficiario asignado");
    lblVehiculosRegistrados = filaMultilinea("Vehículos registrados");
    lblTipo = fila("Tipo de vehículo");
    lblVehiculo = fila("Vehículo estacionado");
    lblPlaca = fila("Placa del vehículo");
    vc->addStretch();
    btnEditarEstado = ui::button("Editar estado", "btnEditarEstado", "acento");
    vc->addWidget(btnEditarEstado);
    medio->addWidget(panelCajon);
    v->addLayout(medio, 1);

    // Acciones inferiores
    barraAcciones = new QWidget;
    auto* acciones = new QHBoxLayout(barraAcciones);
    acciones->setContentsMargins(0, 0, 0, 0);
    acciones->setSpacing(10);
    auto* btnAgregar = ui::button("+  Agregar cajón", "btnAgregarCajon", "azul");
    auto* btnDistribucion = ui::button("Editar distribución", "btnEditarDistribucion", "suave");
    auto* btnActualizar = ui::button("Actualizar mapa", "btnActualizarMapa", "acento");
    acciones->addStretch();
    acciones->addWidget(btnAgregar);
    acciones->addWidget(btnDistribucion);
    acciones->addWidget(btnActualizar);
    v->addWidget(barraAcciones);

    grupoCajones = new QButtonGroup(this);
    connect(grupoCajones, &QButtonGroup::idClicked, this, &ZonasPage::seleccionar);
    connect(grupoZonas, &QButtonGroup::idClicked, this, [this] { emit zonaCambiada(zonaSeleccionada()); });
    connect(btnMenos, &QPushButton::clicked, this, [this] { cambiarZoom(-25); });
    connect(btnMas, &QPushButton::clicked, this, [this] { cambiarZoom(25); });
    connect(btnEditarEstado, &QPushButton::clicked, this, [this] {
        if (seleccionado >= 0) emit editarEstadoRequested(cajones[seleccionado].idCajon);
    });
    connect(btnAgregar, &QPushButton::clicked, this, [this] { emit agregarCajonRequested(zonaSeleccionada()); });
    connect(btnDistribucion, &QPushButton::clicked, this, [this] {
        emit editarDistribucionRequested(seleccionado >= 0 ? cajones[seleccionado].idCajon : 0);
    });
    connect(btnActualizar, &QPushButton::clicked, this, [this] { emit actualizarMapaRequested(); });

    setZonas(kZonas);
    setCajones(zonaSeleccionada(), {});
}

void ZonasPage::setModoLectura(bool soloLectura) {
    barraAcciones->setVisible(!soloLectura);
    btnEditarEstado->setVisible(!soloLectura);
}

void ZonasPage::showEvent(QShowEvent* event) {
    QWidget::showEvent(event);
    emit actualizarMapaRequested();
}

QString ZonasPage::zonaSeleccionada() const {
    auto* boton = grupoZonas->checkedButton();
    return boton ? boton->property("zona").toString() : QString();
}

void ZonasPage::setZonas(const QStringList& zonas) {
    const QString zonaAnterior = zonaSeleccionada();
    const auto botones = grupoZonas->buttons();
    for (auto* boton : botones) {
        grupoZonas->removeButton(boton);
        selectorZonas->removeWidget(boton);
        delete boton;
    }

    for (int i = 0; i < zonas.size(); ++i) {
        auto* boton = ui::button(zonas[i] + "\n— cajones", "btnZona");
        boton->setCheckable(true);
        boton->setProperty("zona", zonas[i]);
        grupoZonas->addButton(boton, i);
        selectorZonas->addWidget(boton, 1);
    }

    if (zonas.isEmpty()) {
        zonaMostrada.clear();
        setCajones(QString(), {});
        return;
    }

    const int indiceAnterior = zonas.indexOf(zonaAnterior);
    const int indiceSeleccionado = indiceAnterior >= 0 ? indiceAnterior : 0;
    if (auto* boton = grupoZonas->button(indiceSeleccionado)) boton->setChecked(true);
}

void ZonasPage::setCapacidadZona(const QString& zona, int capacidad) {
    for (auto* boton : grupoZonas->buttons()) {
        if (boton->property("zona").toString() == zona) {
            const QString valor = capacidad >= 0
                ? QString("Capacidad: %1 cajones").arg(capacidad)
                : "Capacidad sin configurar";
            boton->setText(QString("%1\n%2").arg(zona, valor));
        }
    }
}

void ZonasPage::setCajones(const QString& zona, const QVector<CajonView>& nuevos) {
    zonaMostrada = zona;
    cajones = nuevos;
    seleccionado = -1;
    int registrados = 0, disponibles = 0, ocupados = 0, reservados = 0;
    for (const auto& c : cajones) {
        if (!c.registrado) continue;
        ++registrados;
        disponibles += c.estado == EstadoCajon::Disponible;
        ocupados += c.estado == EstadoCajon::Ocupado;
        reservados += c.estado == EstadoCajon::FueraDeServicio;
    }
    lblTotal->setText(QString::number(registrados));
    lblDisponibles->setText(QString::number(disponibles));
    lblOcupados->setText(QString::number(ocupados));
    lblReservados->setText(QString::number(reservados));
    lblDescripcion->setText(QString("%1 · %2 espacios · %3 cajones registrados")
                                .arg(zona).arg(cajones.size()).arg(registrados));
    for (auto* l : {lblNumero, lblZona, lblEstado, lblBeneficiario, lblVehiculosRegistrados,
                    lblTipo, lblVehiculo, lblPlaca}) l->setText("—");
    btnEditarEstado->setEnabled(false);
    dibujarMapa();
}

void ZonasPage::dibujarMapa() {
    auto* plano = new QWidget;
    plano->setObjectName("planoMapa");
    auto* v = new QVBoxLayout(plano);
    v->setSpacing(3);

    // sección -> fila -> índices
    QMap<QString, QMap<int, QVector<int>>> secciones;
    for (int i = 0; i < cajones.size(); ++i) secciones[cajones[i].seccion][cajones[i].fila].append(i);

    if (secciones.isEmpty()) {
        auto* vacio = ui::label("No hay cajones registrados en esta zona.", "lblVacio");
        vacio->setAlignment(Qt::AlignCenter);
        v->addWidget(vacio);
    }
    QFont fuente = font();
    fuente.setPixelSize(10 * zoom / 100);

    for (auto s = secciones.cbegin(); s != secciones.cend(); ++s) {
        bool primera = true;
        for (const auto& indices : s.value()) {
            auto* h = new QHBoxLayout;
            h->setSpacing(3);
            auto* letra = ui::label(primera ? s.key() : QString(), "lblSeccion");
            letra->setFixedWidth(20);
            h->addWidget(letra);
            h->addStretch();
            const int mitad = (indices.size() + 1) / 2;   // dos bloques separados por pasillo
            for (int k = 0; k < indices.size(); ++k) {
                if (k == mitad) h->addSpacing(26 * zoom / 100);
                const auto& c = cajones[indices[k]];
                auto* b = ui::button(c.numero, "btnCajon");
                b->setProperty("estado", c.registrado ? claveEstado(c.estado) : "sinRegistrar");
                b->setCheckable(true);
                b->setChecked(indices[k] == seleccionado);
                b->setEnabled(c.registrado);
                b->setFont(fuente);
                b->setFixedSize(25 * zoom / 100, 19 * zoom / 100);
                b->setToolTip(c.registrado
                    ? c.numero + " · " + textoEstado(c.estado)
                    : "Espacio sin cajón registrado");
                grupoCajones->addButton(b, indices[k]);
                h->addWidget(b);
            }
            h->addStretch();
            v->addLayout(h);
            primera = false;
        }
        v->addSpacing(18 * zoom / 100);
    }
    v->addStretch();
    areaMapa->setWidget(plano);   // QScrollArea elimina el plano anterior
}

void ZonasPage::seleccionar(int indice) {
    seleccionado = indice;
    const auto& c = cajones[indice];
    lblNumero->setText(c.numero);
    lblZona->setText(zonaMostrada);
    lblEstado->setText(textoCajon(c));
    lblBeneficiario->setText(c.beneficiario.isEmpty() ? "Sin beneficiario asignado" : c.beneficiario);
    lblVehiculosRegistrados->setText(
        c.vehiculosRegistrados.isEmpty() ? "Sin vehículos registrados" : c.vehiculosRegistrados);
    if (!c.registrado) {
        lblTipo->setText("No aplica");
        lblVehiculo->setText("Sin vehículo");
        lblPlaca->setText("—");
        btnEditarEstado->setEnabled(false);
        return;
    }
    if (c.estado == EstadoCajon::Ocupado) {
        lblTipo->setText(c.tipo.isEmpty() ? "Sin estancia activa" : c.tipo);
        lblVehiculo->setText(c.vehiculo.isEmpty() ? "Sin estancia activa" : c.vehiculo);
        lblPlaca->setText(c.placa.isEmpty() ? "Sin estancia activa" : c.placa);
    } else {
        lblTipo->setText("No aplica");
        lblVehiculo->setText("Sin vehículo");
        lblPlaca->setText("—");
    }
    // Regla: un cajón ocupado no se puede marcar fuera de servicio (validar también en backend).
    btnEditarEstado->setEnabled(c.estado != EstadoCajon::Ocupado);
}

void ZonasPage::cambiarZoom(int paso) {
    zoom = qBound(75, zoom + paso, 200);
    lblZoom->setText(QString("%1 %").arg(zoom));
    dibujarMapa();
}
