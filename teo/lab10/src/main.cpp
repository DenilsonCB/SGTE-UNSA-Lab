#include <QApplication>
#include "controlador/ControladorTramites.h"
#include "vista/MainWindow.h"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    ControladorTramites controlador("tramites_prototipo.csv");
    MainWindow ventana(&controlador);
    ventana.show();
    return app.exec();
}
