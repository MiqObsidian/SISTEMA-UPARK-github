#pragma once

class Aplicacion;
class DashboardPage;

// Conecta el Dashboard con el backend: se llena al abrir y se actualiza cada 30 segundos.
void conectarDashboard(Aplicacion& backend, DashboardPage* pagina);