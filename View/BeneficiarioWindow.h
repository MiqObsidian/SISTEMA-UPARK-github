#pragma once
#include "BaseWindow.h"
class RegistroVehiculoPage;
class VehiculosPage;

class BeneficiarioWindow : public BaseWindow {
    Q_OBJECT
public:
    explicit BeneficiarioWindow(QWidget* parent = nullptr);
    RegistroVehiculoPage* registro() const { return paginaRegistro; }
    VehiculosPage* vehiculos() const { return paginaVehiculos; }

private:
    RegistroVehiculoPage* paginaRegistro;
    VehiculosPage* paginaVehiculos;
};
