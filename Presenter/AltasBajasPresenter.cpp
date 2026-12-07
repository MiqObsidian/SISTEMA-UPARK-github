#include "AltasBajasPresenter.h"

#include "BaseWindow.h"
#include "Controller/Aplicacion.h"
#include "DTO/BeneficiarioDTO.h"
#include "AltasBajasPage.h"
#include "ViewTypes.h"

#include <QString>
#include <vector>

namespace {

QString aTexto(const std::string& texto) {
    return QString::fromLocal8Bit(texto.c_str());
}

void cargarBeneficiarios(Aplicacion& backend, BaseWindow* ventana, AltasBajasPage* pagina) {
    std::vector<BeneficiarioDTO> beneficiarios;
    const ResultadoDTO resultado = backend.beneficiarios().listar(beneficiarios);
    if (!resultado.exito) {
        pagina->setBeneficiarios({});
        if (ventana) ventana->mostrarMensaje(aTexto(resultado.mensaje), true);
        return;
    }

    QVector<BeneficiarioFila> filas;
    const std::string tipo = pagina->tipoSeleccionado().toLocal8Bit().toStdString();
    for (const BeneficiarioDTO& beneficiario : beneficiarios) {
        if (beneficiario.tipoBeneficiario != tipo) continue;

        bool idValido = false;
        const int id = aTexto(beneficiario.idBeneficiario).toInt(&idValido);
        if (!idValido || id <= 0) {
            pagina->setBeneficiarios({});
            if (ventana)
                ventana->mostrarMensaje("La base de datos devolvió un beneficiario con un id no válido.", true);
            return;
        }

        BeneficiarioFila fila;
        fila.idBeneficiario = id;
        fila.identificador = aTexto(beneficiario.identificadorInstitucional);
        fila.nombre = aTexto(beneficiario.nombre + " " + beneficiario.apellido).trimmed();
        fila.correo = aTexto(beneficiario.correo);
        fila.activo = beneficiario.estado == "Activo";
        filas.append(fila);
    }

    pagina->setBeneficiarios(filas);
}

}

void conectarAltasBajas(Aplicacion& backend, BaseWindow* ventana, AltasBajasPage* pagina) {
    if (!pagina) return;

    QObject::connect(pagina, &AltasBajasPage::tipoCambiado, pagina,
                     [&backend, ventana, pagina](const QString&) {
        cargarBeneficiarios(backend, ventana, pagina);
    });

    QObject::connect(pagina, &AltasBajasPage::cambiarEstadoRequested, pagina,
                     [&backend, ventana, pagina](const QString& identificador, bool activar) {
        const std::string id = identificador.toLocal8Bit().toStdString();
        const ResultadoDTO resultado = activar
            ? backend.beneficiarios().reactivar(id)
            : backend.beneficiarios().darDeBaja(id);
        if (ventana) ventana->mostrarMensaje(aTexto(resultado.mensaje), !resultado.exito);
        if (resultado.exito) cargarBeneficiarios(backend, ventana, pagina);
    });

    cargarBeneficiarios(backend, ventana, pagina);
}
