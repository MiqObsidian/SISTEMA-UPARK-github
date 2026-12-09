#include "MapaPresenter.h"

#include "BaseWindow.h"
#include "Controller/Aplicacion.h"
#include "DTO/CajonDTO.h"
#include "DTO/ZonaDTO.h"
#include "ZonasPage.h"

#include <QComboBox>
#include <QDialog>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QLineEdit>
#include <QMap>
#include <QPushButton>
#include <QRegularExpression>
#include <QRegularExpressionValidator>
#include <QSpinBox>
#include <algorithm>
#include <memory>
#include <vector>

namespace {

QString aTexto(const std::string& texto) {
    return QString::fromLocal8Bit(texto.c_str());
}

struct Ubicacion {
    QString seccion;
    int fila = 1;
};

QString seccionPorIndice(int indice) {
    QString seccion;
    while (indice >= 0) {
        seccion.prepend(QChar('A' + indice % 26));
        indice = indice / 26 - 1;
    }
    return seccion;
}

bool pedirUbicacion(QWidget* padre, const QString& titulo, const QString& textoAceptar,
                    const QString& seccionActual, int filaActual, Ubicacion& ubicacion) {
    QDialog dialogo(padre);
    dialogo.setWindowTitle(titulo);
    auto* formulario = new QFormLayout(&dialogo);
    auto* seccion = new QLineEdit(seccionActual, &dialogo);
    seccion->setMaxLength(10);
    seccion->setValidator(new QRegularExpressionValidator(
        QRegularExpression("[A-Za-z0-9_-]{1,10}"), seccion));
    auto* fila = new QSpinBox(&dialogo);
    fila->setRange(1, 999);
    fila->setValue(qBound(1, filaActual, 999));
    formulario->addRow("Sección:", seccion);
    formulario->addRow("Fila:", fila);

    auto* botones = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialogo);
    auto* botonAceptar = botones->button(QDialogButtonBox::Ok);
    botonAceptar->setText(textoAceptar);
    botonAceptar->setEnabled(seccion->hasAcceptableInput());
    botones->button(QDialogButtonBox::Cancel)->setText("Cancelar");
    formulario->addRow(botones);
    QObject::connect(seccion, &QLineEdit::textChanged, botonAceptar,
                     [seccion, botonAceptar] { botonAceptar->setEnabled(seccion->hasAcceptableInput()); });
    QObject::connect(botones, &QDialogButtonBox::accepted, &dialogo, &QDialog::accept);
    QObject::connect(botones, &QDialogButtonBox::rejected, &dialogo, &QDialog::reject);

    if (dialogo.exec() != QDialog::Accepted) return false;
    ubicacion.seccion = seccion->text().trimmed().toUpper();
    ubicacion.fila = fila->value();
    return !ubicacion.seccion.isEmpty();
}

bool cargarCajones(Aplicacion& backend,
                   QMap<QString, std::vector<CajonDTO>>& porZona,
                   QMap<QString, int>& capacidadesPorZona,
                   QString& error) {
    porZona.clear();
    capacidadesPorZona.clear();
    std::vector<ZonaDTO> zonas;
    const ResultadoDTO zonasResultado = backend.cajones().listarZonas(zonas);
    if (!zonasResultado.exito) {
        error = aTexto(zonasResultado.mensaje);
        return false;
    }
    for (const ZonaDTO& zona : zonas) {
        const QString nombre = aTexto(zona.nombre).trimmed();
        if (nombre.isEmpty()) {
            porZona.clear();
            capacidadesPorZona.clear();
            error = "La base de datos devolvió una zona sin nombre.";
            return false;
        }
        auto capacidadExistente = capacidadesPorZona.find(nombre);
        if (capacidadExistente == capacidadesPorZona.end()) {
            porZona.insert(nombre, std::vector<CajonDTO>{});
            capacidadesPorZona.insert(nombre, zona.capacidadTotal);
        } else if (zona.capacidadTotal > capacidadExistente.value()) {
            capacidadExistente.value() = zona.capacidadTotal;
        }
    }

    std::vector<CajonDTO> cajones;
    const ResultadoDTO resultado = backend.cajones().listarTodos(cajones);
    if (!resultado.exito) {
        porZona.clear();
        capacidadesPorZona.clear();
        error = aTexto(resultado.mensaje);
        return false;
    }
    for (const CajonDTO& cajon : cajones) {
        const QString nombre = aTexto(cajon.zona).trimmed();
        auto zona = porZona.find(nombre);
        if (nombre.isEmpty() || zona == porZona.end()) {
            porZona.clear();
            capacidadesPorZona.clear();
            error = "La base de datos devolvió un cajón sin una zona válida.";
            return false;
        }
        zona.value().push_back(cajon);
    }

    for (auto it = porZona.begin(); it != porZona.end(); ++it) {
        std::sort(it.value().begin(), it.value().end(), [](const CajonDTO& a, const CajonDTO& b) {
            if (a.seccion != b.seccion) return a.seccion < b.seccion;
            if (a.fila != b.fila) return a.fila < b.fila;
            return QString::fromStdString(a.numCajon).toInt() <
                   QString::fromStdString(b.numCajon).toInt();
        });
    }
    return true;
}

bool convertirEstado(const std::string& estado, EstadoCajon& resultado) {
    if (estado == "Libre") resultado = EstadoCajon::Disponible;
    else if (estado == "Ocupado") resultado = EstadoCajon::Ocupado;
    else if (estado == "Deshabilitado") resultado = EstadoCajon::FueraDeServicio;
    else return false;
    return true;
}

void mostrarZona(ZonasPage* pagina, const QMap<QString, std::vector<CajonDTO>>& porZona,
                 const QMap<QString, int>& capacidadesPorZona) {
    QVector<CajonView> vista;
    const QString zona = pagina->zonaSeleccionada();
    const auto cajones = porZona.value(zona);
    QMap<QString, QMap<int, int>> cajonesPorUbicacion;
    vista.reserve(static_cast<int>(cajones.size()));
    for (int i = 0; i < static_cast<int>(cajones.size()); ++i) {
        const CajonDTO& cajon = cajones[static_cast<size_t>(i)];
        bool idValido = false;
        bool numeroValido = false;
        const int id = QString::fromStdString(cajon.idCajon).toInt(&idValido);
        const int numero = QString::fromStdString(cajon.numCajon).toInt(&numeroValido);
        const QString seccion = aTexto(cajon.seccion).trimmed();
        EstadoCajon estado;
        if (!idValido || !numeroValido || seccion.isEmpty() || cajon.fila <= 0 ||
            !convertirEstado(cajon.estado, estado)) {
            if (auto* ventana = BaseWindow::de(pagina))
                ventana->mostrarMensaje("La base de datos devolvió un cajón con datos no válidos.", true);
            pagina->setCajones(zona, {});
            return;
        }

        CajonView item;
        item.idCajon = id;
        item.numero = QString("%1").arg(numero, 3, 10, QChar('0'));
        item.seccion = seccion;
        item.fila = cajon.fila;
        item.estado = estado;
        item.tipo = aTexto(cajon.tipoVehiculo);
        item.vehiculo = QString("%1 %2")
            .arg(aTexto(cajon.fabricanteVehiculo), aTexto(cajon.modeloVehiculo))
            .trimmed();
        item.placa = aTexto(cajon.placaVehiculo);
        item.beneficiario = aTexto(cajon.nombreBeneficiario).trimmed();
        const QString identificador = aTexto(cajon.identificadorBeneficiario).trimmed();
        if (!identificador.isEmpty()) {
            item.beneficiario = item.beneficiario.isEmpty()
                ? identificador
                : item.beneficiario + " (" + identificador + ")";
        }
        item.vehiculosRegistrados = aTexto(cajon.vehiculosRegistrados).trimmed();
        vista.append(item);
        ++cajonesPorUbicacion[seccion][cajon.fila];
    }

    int espaciosSinRegistrar = capacidadesPorZona.value(zona, -1) - vista.size();
    int indiceSeccion = 0;
    while (espaciosSinRegistrar > 0) {
        const QString seccion = seccionPorIndice(indiceSeccion++);
        for (int fila = 1; fila <= 2 && espaciosSinRegistrar > 0; ++fila) {
            const int registrados = cajonesPorUbicacion.value(seccion).value(fila);
            for (int i = registrados; i < 23 && espaciosSinRegistrar > 0; ++i) {
                CajonView espacio;
                espacio.numero = "—";
                espacio.seccion = seccion;
                espacio.fila = fila;
                espacio.registrado = false;
                vista.append(espacio);
                --espaciosSinRegistrar;
            }
        }
    }
    pagina->setCajones(zona, vista);
}

void actualizarMapa(Aplicacion& backend, BaseWindow* ventana, ZonasPage* pagina,
                    QMap<QString, std::vector<CajonDTO>>& porZona,
                    QMap<QString, int>& capacidadesPorZona) {
    QString error;
    if (!cargarCajones(backend, porZona, capacidadesPorZona, error)) {
        if (ventana) ventana->mostrarMensaje(error, true);
        return;
    }

    QStringList zonas = porZona.keys();
    pagina->setZonas(zonas);
    for (auto it = capacidadesPorZona.cbegin(); it != capacidadesPorZona.cend(); ++it)
        pagina->setCapacidadZona(it.key(), it.value());
    mostrarZona(pagina, porZona, capacidadesPorZona);
}

}

void conectarMapa(Aplicacion& backend, BaseWindow* ventana, ZonasPage* pagina,
                  bool permiteEditar) {
    if (!pagina) return;

    auto cajonesPorZona = std::make_shared<QMap<QString, std::vector<CajonDTO>>>();
    auto capacidadesPorZona = std::make_shared<QMap<QString, int>>();
    auto recargar = [&backend, ventana, pagina, cajonesPorZona, capacidadesPorZona](const QString&) {
        actualizarMapa(backend, ventana, pagina, *cajonesPorZona, *capacidadesPorZona);
    };
    QObject::connect(pagina, &ZonasPage::actualizarMapaRequested, pagina,
                     [recargar, pagina] { recargar(pagina->zonaSeleccionada()); });
    QObject::connect(pagina, &ZonasPage::zonaCambiada, pagina,
                     [pagina, cajonesPorZona, capacidadesPorZona](const QString&) {
        mostrarZona(pagina, *cajonesPorZona, *capacidadesPorZona);
    });

    if (permiteEditar) {
        QObject::connect(pagina, &ZonasPage::editarEstadoRequested, pagina,
                         [&backend, ventana, pagina, cajonesPorZona, recargar](int idCajon) {
            const QString zona = pagina->zonaSeleccionada();
            const auto cajones = cajonesPorZona->value(zona);
            const auto it = std::find_if(cajones.begin(), cajones.end(), [idCajon](const CajonDTO& cajon) {
                return QString::fromStdString(cajon.idCajon).toInt() == idCajon;
            });
            if (it == cajones.end()) {
                if (ventana) ventana->mostrarMensaje("No se encontró el cajón seleccionado. Actualiza el mapa e inténtalo de nuevo.", true);
                return;
            }

            if (it->estado == "Ocupado") {
                if (ventana) ventana->mostrarMensaje("Un cajón ocupado no puede cambiarse manualmente de estado.", true);
                return;
            }
            if (it->estado != "Libre" && it->estado != "Deshabilitado") {
                if (ventana) ventana->mostrarMensaje("El estado del cajón no permite realizar este cambio.", true);
                return;
            }
            const std::string nuevoEstado = it->estado == "Libre" ? "Deshabilitado" : "Libre";
            ModalSpec modal;
            modal.etiqueta = "CONFIRMACIÓN";
            modal.titulo = QString("¿Cambiar el cajón %1 a %2?")
                .arg(QString::fromStdString(it->numCajon), aTexto(nuevoEstado));
            modal.texto = "El cambio se validará y guardará mediante las reglas existentes del sistema.";
            modal.tonoNota = "aviso";
            modal.nota = "Los cajones ocupados no pueden modificarse.";
            modal.botones = {{"Cancelar", "chip"}, {"Confirmar cambio", "primario"}};
            if (ventana) {
                ventana->mostrarModal(modal, [&backend, ventana, recargar, zona, cajon = *it, nuevoEstado](int boton) {
                    if (boton != 1) return;
                    const int numero = QString::fromStdString(cajon.numCajon).toInt();
                    const ResultadoDTO resultado = backend.cajones().cambiarEstado(
                        numero, cajon.zona, nuevoEstado);
                    if (!resultado.exito) {
                        ventana->mostrarMensaje(aTexto(resultado.mensaje), true);
                        return;
                    }
                    ventana->mostrarMensaje(aTexto(resultado.mensaje));
                    recargar(zona);
                });
            }
        });

        QObject::connect(pagina, &ZonasPage::editarDistribucionRequested, pagina,
                         [&backend, ventana, pagina, cajonesPorZona, recargar](int idCajon) {
            if (idCajon <= 0) {
                if (ventana) ventana->mostrarMensaje("Selecciona un cajón para editar su ubicación.", true);
                return;
            }
            const QString zona = pagina->zonaSeleccionada();
            const auto cajones = cajonesPorZona->value(zona);
            const auto it = std::find_if(cajones.begin(), cajones.end(), [idCajon](const CajonDTO& cajon) {
                return QString::fromStdString(cajon.idCajon).toInt() == idCajon;
            });
            if (it == cajones.end()) {
                if (ventana) ventana->mostrarMensaje("No se encontró el cajón seleccionado. Actualiza el mapa e inténtalo de nuevo.", true);
                return;
            }
            if (it->estado == "Ocupado") {
                if (ventana) ventana->mostrarMensaje("No se puede cambiar la ubicación de un cajón ocupado.", true);
                return;
            }

            Ubicacion ubicacion{aTexto(it->seccion).trimmed(), it->fila};
            if (!pedirUbicacion(ventana, "Editar ubicación del cajón", "Guardar ubicación", ubicacion.seccion,
                                ubicacion.fila, ubicacion))
                return;
            const ResultadoDTO resultado = backend.cajones().cambiarUbicacion(
                idCajon, ubicacion.seccion.toLocal8Bit().toStdString(), ubicacion.fila);
            if (!resultado.exito) {
                if (ventana) ventana->mostrarMensaje(aTexto(resultado.mensaje), true);
                return;
            }
            if (ventana) ventana->mostrarMensaje(aTexto(resultado.mensaje));
            recargar(zona);
        });

        QObject::connect(pagina, &ZonasPage::agregarCajonRequested, pagina,
                         [&backend, ventana, recargar, cajonesPorZona](const QString& zona) {
            if (!ventana) return;
            QString seccionInicial = "A";
            int filaInicial = 1;
            const auto actuales = cajonesPorZona->value(zona);
            for (const CajonDTO& cajon : actuales) {
                const QString seccionActual = aTexto(cajon.seccion).trimmed();
                if (seccionActual > seccionInicial ||
                    (seccionActual == seccionInicial && cajon.fila > filaInicial)) {
                    seccionInicial = seccionActual;
                    filaInicial = cajon.fila;
                }
            }
            Ubicacion ubicacion{seccionInicial, filaInicial};
            if (!pedirUbicacion(ventana, "Ubicación del nuevo cajón", "Continuar", ubicacion.seccion,
                                ubicacion.fila, ubicacion))
                return;
            ModalSpec modal;
            modal.etiqueta = "AGREGAR CAJÓN";
            modal.titulo = QString("Agregar cajón a %1").arg(zona);
            modal.texto = QString("Se asignará automáticamente el siguiente número disponible en la sección %1, fila %2 y quedará libre.")
                .arg(ubicacion.seccion).arg(ubicacion.fila);
            modal.nota = "La zona no puede superar su capacidad configurada.";
            modal.tonoNota = "aviso";
            modal.botones = {{"Cancelar", "chip"}, {"Agregar cajón", "primario"}};
            ventana->mostrarModal(modal, [&backend, ventana, recargar, zona, ubicacion](int boton) {
                if (boton != 1) return;
                const ResultadoDTO resultado = backend.cajones().agregar(
                    zona.toLocal8Bit().toStdString(),
                    ubicacion.seccion.toLocal8Bit().toStdString(),
                    ubicacion.fila);
                if (!resultado.exito) {
                    ventana->mostrarMensaje(aTexto(resultado.mensaje), true);
                    return;
                }
                ventana->mostrarMensaje(aTexto(resultado.mensaje));
                recargar(zona);
            });
        });

    }

    actualizarMapa(backend, ventana, pagina, *cajonesPorZona, *capacidadesPorZona);
}
