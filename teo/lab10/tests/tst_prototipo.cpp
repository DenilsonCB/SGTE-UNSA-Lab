#include <QtTest/QtTest>
#include <QSignalSpy>
#include <QTemporaryFile>
#include "controlador/ControladorTramites.h"
#include "modelo/TramiteFactory.h"

class TestPrototipoMVC : public QObject {
    Q_OBJECT

private slots:
    void creacionPolimorficaPorFactory() {
        auto m = TramiteFactory::crearTramite("Matricula", "EXP-101", "72849103", "Choquehuanca Brayan");
        auto c = TramiteFactory::crearTramite("Carta Practicas", "EXP-102", "74102938", "Callo Kevin");
        auto g = TramiteFactory::crearTramite("Grado Bachiller", "EXP-103", "71928374", "Ticona Jose");

        QCOMPARE(QString::fromStdString(m->obtenerTipo()), QString("Matricula"));
        QCOMPARE(m->calcularCosto(), 45.00);
        QCOMPARE(c->calcularCosto(), 25.00);
        QCOMPARE(g->calcularCosto(), 120.00);
    }

    void rechazoDniInvalidoYEmisionError() {
        ControladorTramites ctrl("");
        QSignalSpy spyError(&ctrl, &ControladorTramites::errorOcurrido);
        bool ok = ctrl.registrarTramite("EXP-201", "Matricula", "1234", "Estudiante Prueba");
        QVERIFY(!ok);
        QCOMPARE(ctrl.contarTotal(), 0);
        QCOMPARE(spyError.count(), 1);
    }

    void flujoControladorYBusquedaSinGui() {
        ControladorTramites ctrl("");
        QSignalSpy spyAct(&ctrl, &ControladorTramites::tramitesActualizados);

        QVERIFY(ctrl.registrarTramite("EXP-301", "Matricula", "72849103", "Choquehuanca Bedoya Brayan"));
        QVERIFY(ctrl.registrarTramite("EXP-302", "Grado Bachiller", "74102938", "Callo Ccagiavilca Kevin"));
        QCOMPARE(spyAct.count(), 2);
        QCOMPARE(ctrl.contarTotal(), 2);

        auto filtrados = ctrl.buscar("Bachiller");
        QCOMPARE(filtrados.size(), static_cast<std::size_t>(1));
        QCOMPARE(QString::fromStdString(filtrados[0]->getCodigo()), QString("EXP-302"));
    }

    void persistenciaCsvEnRutaTemporal() {
        QTemporaryFile temp;
        QVERIFY(temp.open());
        const std::string ruta = temp.fileName().toStdString();
        temp.close();

        {
            ControladorTramites escritor(ruta);
            QVERIFY(escritor.registrarTramite("EXP-401", "Carta Practicas", "71928374", "Ticona Saure Jose"));
        }
        {
            ControladorTramites lector(ruta);
            QCOMPARE(lector.contarTotal(), 1);
            auto todos = lector.obtenerTodosLectura();
            QCOMPARE(QString::fromStdString(todos[0]->getCodigo()), QString("EXP-401"));
            QCOMPARE(todos[0]->calcularCosto(), 25.00);
        }
    }
};

QTEST_GUILESS_MAIN(TestPrototipoMVC)
#include "tst_prototipo.moc"
