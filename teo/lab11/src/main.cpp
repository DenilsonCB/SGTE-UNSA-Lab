#include <QApplication>
#include "controlador/ControladorTramites.h"
#include "modelo/ConfiguracionUNSA.h"
#include "vista/MainWindow.h"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    ControladorTramites controlador(ConfiguracionUNSA::instancia().getRutaArchivo(), true);
    MainWindow ventana(&controlador);
    ventana.show();
    return app.exec();
}
