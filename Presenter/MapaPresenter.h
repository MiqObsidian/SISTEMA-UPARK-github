#pragma once

class Aplicacion;
class BaseWindow;
class ZonasPage;

void conectarMapa(Aplicacion& backend, BaseWindow* ventana, ZonasPage* pagina,
                  bool permiteEditar);
