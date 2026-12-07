#include "OperadorWindow.h"
#include "BackendUi.h"
#include "../Controller/Aplicacion.h"
#include "DashboardPage.h"
#include "IncidenciasPage.h"
#include "RegistrarEntradaPage.h"
#include "RegistrarSalidaPage.h"
#include "VehiculosDentroPage.h"
#include "ZonasPage.h"

#include <algorithm>
#include <memory>

namespace {
QString qt(const std::string& value) {
    return QString::fromLocal8Bit(value.c_str());
}

QString duracion(const QString& minutosTexto) {
    bool ok = false;
    const int minutos = minutosTexto.toInt(&ok);
    if (!ok) return QString();
    if (minutos < 60) return QString("%1 min").arg(minutos);
    return QString("%1 h %2 min").arg(minutos / 60).arg(minutos % 60);
}

EstanciaFila filaEstancia(const RegistroDTO& registro) {
    const QString fechaHora = qt(registro.fechaHoraEntrada);
    return {qt(registro.idRegistro), qt(registro.placa), qt(registro.nombreBeneficiario),
            qt(registro.zona), qt(registro.numCajon),
            fechaHora.size() >= 16 ? fechaHora.mid(11, 5) : fechaHora,
            duracion(qt(registro.tiempoMinutos)), "Dentro"};
}
}

OperadorWindow::OperadorWindow(QWidget* parent)
    : BaseWindow(parent), paginaDashboard(new DashboardPage), paginaEntrada(new RegistrarEntradaPage),
      paginaDentro(new VehiculosDentroPage), paginaSalida(new RegistrarSalidaPage), paginaMapa(new ZonasPage),
      paginaIncidencias(new IncidenciasPage) {
    setWindowTitle("UPARK - Operador");
    paginaMapa->setModoLectura(true);   // el operador consulta el mapa; la distribución es del administrador
    idxDashboard = agregarPagina("Dashboard", "dashboard", paginaDashboard);
    idxEntrada = agregarPagina("Registrar entrada", "registrar_entrada", paginaEntrada);
    idxDentro = agregarPagina("Vehículos dentro", "vehiculo", paginaDentro);
    idxSalida = agregarPagina("Registrar salida", "registrar_salida", paginaSalida);
    idxMapa = agregarPagina("Mapa de\nestacionamiento", "mapa", paginaMapa);
    agregarPagina("Incidencias", "avisos_incidencias", paginaIncidencias);

    connect(paginaDashboard, &DashboardPage::accionRequested, this, [this](const QString& k) {
        mostrarPagina(k == "entrada" ? idxEntrada : k == "salida" ? idxSalida : k == "mapa" ? idxMapa : idxDentro);
    });
    connect(paginaEntrada, &RegistrarEntradaPage::irDashboardRequested, this, [this] { mostrarPagina(idxDashboard); });
    connect(paginaSalida, &RegistrarSalidaPage::verVehiculosDentroRequested, this, [this] { mostrarPagina(idxDentro); });
}

void OperadorWindow::conectarBackend(Aplicacion& backend) {
    auto actualizarDashboard = [this, &backend] {
        ui_backend::actualizarDashboard(backend, paginaDashboard, this);
    };

    auto cargarEstancias = [this, &backend](const FiltrosEstancias& filtros) {
        std::vector<RegistroDTO> registros;
        const ResultadoDTO resultado = backend.acceso().consultarVehiculosDentro(registros);
        if (!resultado.exito) {
            paginaDentro->setEstancias({}, 0, 0);
            mostrarMensaje(qt(resultado.mensaje), true);
            return;
        }

        QStringList zonas;
        for (const RegistroDTO& r : registros) {
            const QString zona = qt(r.zona);
            if (!zona.isEmpty() && !zonas.contains(zona)) zonas.append(zona);
        }
        paginaDentro->setZonas(zonas);

        QVector<EstanciaFila> filas;
        filas.reserve(static_cast<int>(registros.size()));
        for (const RegistroDTO& r : registros) {
            const EstanciaFila fila = filaEstancia(r);
            if (!filtros.placa.isEmpty() &&
                !fila.placa.contains(filtros.placa, Qt::CaseInsensitive)) continue;
            if (!filtros.folio.isEmpty() && !fila.folio.contains(filtros.folio)) continue;
            if (!filtros.zona.isEmpty() && fila.zona != filtros.zona) continue;
            const QDate fechaRegistro = QDate::fromString(qt(r.fechaHoraEntrada).left(10), "yyyy-MM-dd");
            if (filtros.fecha.isValid() && fechaRegistro != filtros.fecha) continue;
            filas.append(fila);
        }

        constexpr int filasPorPagina = 10;
        const int paginas = qMax(1, (filas.size() + filasPorPagina - 1) / filasPorPagina);
        const int pagina = qBound(1, paginaEstancias_, paginas);
        paginaEstancias_ = pagina;
        const int inicio = (pagina - 1) * filasPorPagina;
        paginaDentro->setEstancias(filas.mid(inicio, filasPorPagina), filas.size(),
                                   filas.isEmpty() ? 0 : inicio + 1);
        paginaDentro->setPagina(pagina, paginas);
    };

    connect(this, &BaseWindow::paginaCambiada, this,
            [this, &backend, actualizarDashboard, cargarEstancias](int indice) {
        if (indice == idxDashboard) actualizarDashboard();
        else if (indice == idxDentro) cargarEstancias(paginaDentro->filtros());
    });

    connect(paginaEntrada, &RegistrarEntradaPage::consultarRequested, this,
            [this, &backend](const QString& identificador) {
        const std::string id = identificador.toLocal8Bit().toStdString();
        BeneficiarioDTO beneficiario;
        ResultadoDTO resultado = backend.beneficiarios().consultar(id, beneficiario);
        if (!resultado.exito) {
            paginaEntrada->mostrarNoEncontrado(qt(resultado.mensaje));
            return;
        }

        bool periodoVigente = false;
        resultado = backend.beneficiarios().periodoVigente(id, periodoVigente);
        if (!resultado.exito) {
            paginaEntrada->mostrarNoEncontrado(qt(resultado.mensaje));
            return;
        }

        std::vector<VehiculoDTO> vehiculos;
        resultado = backend.beneficiarios().consultarVehiculos(id, vehiculos);
        if (!resultado.exito) {
            paginaEntrada->mostrarNoEncontrado(qt(resultado.mensaje));
            return;
        }

        std::vector<RegistroDTO> dentro;
        resultado = backend.acceso().consultarVehiculosDentro(dentro);
        if (!resultado.exito) {
            paginaEntrada->mostrarNoEncontrado(qt(resultado.mensaje));
            return;
        }

        BeneficiarioInfo info;
        info.encontrado = true;
        info.nombre = qt(beneficiario.nombre + " " + beneficiario.apellido);
        info.tipo = qt(beneficiario.tipoBeneficiario);
        info.identificador = identificador;
        info.zona = qt(beneficiario.areaEstacionamiento);
        info.cajon = qt(beneficiario.cajonAsignado);
        info.autorizacionVigente = beneficiario.estado == "Activo" && periodoVigente;
        info.autorizacion = beneficiario.estado != "Activo" ? "Beneficiario inactivo"
                            : periodoVigente ? "Autorización vigente" : "Autorización vencida";
        info.detalleAutorizacion = QString("Periodo %1 · %2 a %3")
            .arg(qt(beneficiario.periodoAutorizacion),
                 qt(beneficiario.periodoInicio), qt(beneficiario.periodoFin));

        for (const VehiculoDTO& vehiculo : vehiculos) {
            bool idValido = false;
            const int idVehiculo = qt(vehiculo.idVehiculo).toInt(&idValido);
            if (!idValido) {
                paginaEntrada->mostrarNoEncontrado("La base devolvió un identificador de vehículo inválido.");
                return;
            }
            info.vehiculos.append({idVehiculo, qt(vehiculo.placa),
                                   qt(vehiculo.marca), qt(vehiculo.modelo)});
        }

        const bool yaEstaDentro = std::any_of(dentro.begin(), dentro.end(),
            [&beneficiario](const RegistroDTO& r) {
                return r.idBeneficiario == beneficiario.idBeneficiario;
            });
        CajonDTO cajon;
        bool cajonValido = false;
        bool cajonLibre = false;
        bool numeroCajonValido = false;
        QString errorCajon;
        const int numeroCajon = QString::fromLocal8Bit(beneficiario.cajonAsignado.c_str())
                                    .toInt(&numeroCajonValido);
        if (numeroCajonValido && !beneficiario.areaEstacionamiento.empty()) {
            resultado = backend.cajones().consultar(
                numeroCajon, beneficiario.areaEstacionamiento, cajon);
            cajonValido = resultado.exito;
            cajonLibre = cajonValido && cajon.estado == "Libre";
            if (!resultado.exito) errorCajon = qt(resultado.mensaje);
        }

        info.puedeIngresar = info.autorizacionVigente && !yaEstaDentro &&
                             cajonLibre && !info.vehiculos.isEmpty();
        info.estadoEntrada = yaEstaDentro ? "El beneficiario ya tiene un vehículo dentro"
                            : !info.autorizacionVigente ? "No cumple la autorización vigente"
                            : !cajonValido ? (errorCajon.isEmpty()
                                ? "No se pudo validar el cajón asignado" : errorCajon)
                            : !cajonLibre ? "El cajón asignado no está libre"
                            : info.vehiculos.isEmpty() ? "No tiene vehículos registrados"
                            : "Cajón asignado disponible";
        paginaEntrada->mostrarBeneficiario(info);
    });

    connect(paginaEntrada, &RegistrarEntradaPage::confirmarRequested, this,
            [this, &backend, actualizarDashboard, cargarEstancias](const EntradaForm& datos) {
        std::vector<VehiculoDTO> vehiculos;
        ResultadoDTO resultado = backend.beneficiarios().consultarVehiculos(
            datos.identificador.toLocal8Bit().toStdString(), vehiculos);
        if (!resultado.exito) {
            mostrarMensaje(qt(resultado.mensaje), true);
            return;
        }

        const auto vehiculo = std::find_if(vehiculos.begin(), vehiculos.end(),
            [&datos](const VehiculoDTO& v) {
                return QString::fromLocal8Bit(v.idVehiculo.c_str()).toInt() == datos.idVehiculo;
            });
        if (vehiculo == vehiculos.end()) {
            mostrarMensaje("El vehículo seleccionado ya no pertenece al beneficiario.", true);
            return;
        }

        resultado = backend.acceso().registrarEntrada(
            datos.identificador.toLocal8Bit().toStdString(), vehiculo->placa);
        if (!resultado.exito) {
            mostrarMensaje(qt(resultado.mensaje), true);
            return;
        }

        mostrarMensaje(QString("Entrada registrada. Folio %1.").arg(qt(resultado.dato)));
        paginaEntrada->limpiar();
        actualizarDashboard();
        cargarEstancias(paginaDentro->filtros());
    });

    connect(paginaSalida, &RegistrarSalidaPage::buscarRequested, this,
            [this, &backend](const QString& consulta) {
        std::vector<RegistroDTO> registros;
        const ResultadoDTO resultado = backend.acceso().consultarVehiculosDentro(registros);
        if (!resultado.exito) {
            paginaSalida->mostrarNoEncontrada(qt(resultado.mensaje));
            return;
        }

        const auto registro = std::find_if(registros.begin(), registros.end(),
            [&consulta](const RegistroDTO& r) {
                return QString::fromLocal8Bit(r.idRegistro.c_str()).compare(
                           consulta, Qt::CaseInsensitive) == 0 ||
                       QString::fromLocal8Bit(r.placa.c_str()).compare(
                           consulta, Qt::CaseInsensitive) == 0;
            });
        if (registro == registros.end()) {
            paginaSalida->mostrarNoEncontrada("No se encontró una estancia activa con ese folio o placa.");
            return;
        }

        EstanciaDetalle detalle;
        detalle.encontrada = true;
        detalle.folio = qt(registro->idRegistro);
        detalle.estado = "Dentro";
        detalle.placa = qt(registro->placa);
        detalle.beneficiario = qt(registro->nombreBeneficiario);
        detalle.identificador = qt(registro->identificadorBeneficiario);
        detalle.zonaCajon = QString("%1 · Cajón %2").arg(qt(registro->zona), qt(registro->numCajon));
        detalle.fechaEntrada = ui_backend::fechaCorta(qt(registro->fechaHoraEntrada));
        detalle.horaEntrada = ui_backend::horaCorta(qt(registro->fechaHoraEntrada));
        detalle.transcurrido = duracion(qt(registro->tiempoMinutos));
        if (registro->solicitudSalida == "1") {
            detalle.solicitud = "Solicitud de salida";
            detalle.solicitudEstado = "Pendiente";
            detalle.solicitudNota = "El beneficiario solicitó retirarse.";
        } else {
            detalle.solicitud = "Sin solicitud de salida";
            detalle.solicitudEstado = "No solicitada";
            detalle.solicitudNota = "El beneficiario debe solicitar la salida antes de que el operador la confirme.";
        }
        paginaSalida->mostrarEstancia(detalle);
    });

    connect(paginaSalida, &RegistrarSalidaPage::salidaConfirmada, this,
            [this, &backend, actualizarDashboard, cargarEstancias](const QString& folio) {
        std::vector<RegistroDTO> registros;
        ResultadoDTO resultado = backend.acceso().consultarVehiculosDentro(registros);
        if (!resultado.exito) {
            paginaSalida->mostrarNoEncontrada(qt(resultado.mensaje));
            mostrarMensaje(qt(resultado.mensaje), true);
            return;
        }
        const auto registro = std::find_if(registros.begin(), registros.end(),
            [&folio](const RegistroDTO& r) {
                return QString::fromLocal8Bit(r.idRegistro.c_str()) == folio;
            });
        if (registro == registros.end()) {
            mostrarMensaje("La estancia ya no está activa. Actualiza la búsqueda.", true);
            return;
        }
        if (registro->identificadorBeneficiario.empty()) {
            mostrarMensaje("El registro no contiene la boleta o número de empleado requerido.", true);
            return;
        }

        resultado = backend.acceso().confirmarSalida(registro->identificadorBeneficiario);
        if (!resultado.exito) {
            paginaSalida->mostrarNoEncontrada(qt(resultado.mensaje));
            mostrarMensaje(qt(resultado.mensaje), true);
            return;
        }

        mostrarMensaje(QString("Salida registrada. Folio %1.").arg(folio));
        paginaSalida->limpiar();
        actualizarDashboard();
        cargarEstancias(paginaDentro->filtros());
    });

    connect(paginaDentro, &VehiculosDentroPage::buscarRequested, this, cargarEstancias);
    connect(paginaDentro, &VehiculosDentroPage::limpiarFiltrosRequested, this,
            [this, cargarEstancias] { cargarEstancias(paginaDentro->filtros()); });
    connect(paginaDentro, &VehiculosDentroPage::paginaSolicitada, this,
            [this, cargarEstancias](int delta) {
        paginaEstancias_ += delta;
        cargarEstancias(paginaDentro->filtros());
    });

    actualizarDashboard();
}
