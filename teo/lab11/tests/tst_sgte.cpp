#include <QtTest/QtTest>
#include <QSignalSpy>
#include <QTemporaryFile>
#include <sstream>
#include <type_traits>
#include "controlador/AuditoriaConcurrente.h"
#include "controlador/ControladorTramites.h"
#include "modelo/ConfiguracionUNSA.h"
#include "modelo/Repositorio.h"
#include "modelo/Tramite.h"

class TestsSgTe : public QObject {
    Q_OBJECT

private slots:
    void jerarquiaPolimorficaBasica() {
        auto reg = std::make_shared<EstrategiaTasaRegular>();
        std::shared_ptr<Tramite> m = std::make_shared<TramiteMatricula>("EXP-01", "72849103", "Brayan", reg);
        std::shared_ptr<Tramite> c = std::make_shared<TramiteCartaPracticas>("EXP-02", "74102938", "Kevin", reg);
        std::shared_ptr<Tramite> g = std::make_shared<TramiteGradoBachiller>("EXP-03", "71928374", "Jose", reg);

        QCOMPARE(m->obtenerPrioridad(), 2);
        QCOMPARE(c->obtenerPrioridad(), 3);
        QCOMPARE(g->obtenerPrioridad(), 1);
        QCOMPARE(m->calcularCostoFinal(), 45.0);
        QCOMPARE(c->calcularCostoFinal(), 25.0);
        QCOMPARE(g->calcularCostoFinal(), 120.0);
    }

    void validacionesYExcepcionesDeDominio() {
        QVERIFY_THROWS_EXCEPTION(
            ExcepcionValidacion,
            TramiteFactory::crearTramite("Matricula", "", "72849103", "Brayan", "Regular"));
        QVERIFY_THROWS_EXCEPTION(
            ExcepcionValidacion,
            TramiteFactory::crearTramite("Matricula", "EXP-04", "123", "Brayan", "Regular"));
        QVERIFY_THROWS_EXCEPTION(
            ExcepcionValidacion,
            TramiteFactory::crearTramite("Invalido", "EXP-05", "72849103", "Brayan", "Regular"));
    }

    void patronFactoryMethod() {
        auto t = TramiteFactory::crearTramite("Grado Bachiller", "EXP-06", "72849103", "Brayan", "Beca 50%", true);
        QVERIFY(t->esUrgente());
        QCOMPARE(t->obtenerPrioridad(), 0);
        QCOMPARE(t->calcularCostoFinal(), 80.0);
    }

    void patronStrategyModalidades() {
        auto reg = TramiteFactory::crearTramite("Grado Bachiller", "EXP-07", "72849103", "A", "Regular");
        auto beca = TramiteFactory::crearTramite("Grado Bachiller", "EXP-08", "72849104", "B", "Beca 50%");
        auto exo = TramiteFactory::crearTramite("Grado Bachiller", "EXP-09", "72849105", "C", "Exonerado");

        QCOMPARE(reg->calcularCostoFinal(), 120.0);
        QCOMPARE(beca->calcularCostoFinal(), 60.0);
        QCOMPARE(exo->calcularCostoFinal(), 0.0);
    }

    void patronDecoratorRecargoYPrioridad() {
        auto base = TramiteFactory::crearTramite("Carta Practicas", "EXP-10", "72849103", "A", "Regular", false);
        auto urgente = std::make_shared<TramiteUrgenteDecorator>(base);

        QCOMPARE(base->calcularCostoFinal(), 25.0);
        QCOMPARE(urgente->calcularCostoFinal(), 45.0);
        QCOMPARE(urgente->obtenerPrioridad(), 0);
        QVERIFY(urgente->obtenerTipo().find("[URGENTE]") != std::string::npos);
    }

    void patronSingletonInstanciaUnica() {
        ConfiguracionUNSA& c1 = ConfiguracionUNSA::instancia();
        ConfiguracionUNSA& c2 = ConfiguracionUNSA::instancia();
        QCOMPARE(&c1, &c2);
        QCOMPARE(QString::fromStdString(c1.getSemestreActivo()), QString("2026-B"));
    }

    void repositorioGenericoYAlgoritmosStl() {
        Repositorio<Tramite> repo;
        repo.agregar(TramiteFactory::crearTramite("Matricula", "EXP-11", "72849103", "A", "Regular", false));
        repo.agregar(TramiteFactory::crearTramite("Grado Bachiller", "EXP-12", "74102938", "B", "Beca 50%", true));

        QVERIFY_THROWS_EXCEPTION(
            ExcepcionValidacion,
            repo.agregar(TramiteFactory::crearTramite("Matricula", "EXP-11", "71928374", "C", "Regular")));

        QCOMPARE(repo.calcularMontoTotal(), 125.0);
        int urgentes = repo.contarSegun([](const std::shared_ptr<Tramite>& t) { return t->esUrgente(); });
        QCOMPARE(urgentes, 1);

        repo.ordenarPorPrioridad();
        QCOMPARE(QString::fromStdString(repo.obtenerTodos()[0]->getCodigo()), QString("EXP-12"));
    }

    void sobrecargaNaturalDeOperadores() {
        auto normal = TramiteFactory::crearTramite("Carta Practicas", "EXP-20", "72849103", "A", "Regular", false);
        auto alta = TramiteFactory::crearTramite("Grado Bachiller", "EXP-21", "74102938", "B", "Regular", false);
        auto copiaMismoCodigo = TramiteFactory::crearTramite("Matricula", "EXP-20", "71928374", "C", "Regular", false);

        QVERIFY(*alta < *normal);
        QVERIFY(*normal == *copiaMismoCodigo);

        std::ostringstream oss;
        oss << *alta;
        QVERIFY(oss.str().find("[EXP-21]") != std::string::npos);
    }

    void controladorDesacopladoYVistaConst() {
        using RetornoVista = decltype(std::declval<const ControladorTramites>().obtenerTodosLectura());
        static_assert(std::is_const_v<RetornoVista::value_type::element_type>,
                      "La vista debe recibir punteros a Tramite const");

        ControladorTramites ctrl("", false);
        QSignalSpy spyAct(&ctrl, &ControladorTramites::tramitesActualizados);
        QSignalSpy spyErr(&ctrl, &ControladorTramites::errorOcurrido);

        QVERIFY(ctrl.registrarTramite("EXP-30", "Matricula", "72849103", "Brayan", "Regular", false));
        QVERIFY(!ctrl.registrarTramite("EXP-31", "Matricula", "99", "Invalido", "Regular", false));
        QCOMPARE(spyAct.count(), 1);
        QCOMPARE(spyErr.count(), 1);
        QCOMPARE(ctrl.contarTotal(), 1);
    }

    void auditoriaConcurrenteSinCondicionesDeCarrera() {
        std::vector<std::shared_ptr<Tramite>> lote;
        lote.reserve(1000);
        for (int i = 0; i < 1000; ++i) {
            const std::string cod = "EXP-" + std::to_string(1000 + i);
            const std::string dni = std::to_string(70000000 + i);
            const bool urg = (i % 4 == 0);
            const std::string mod = (i % 3 == 0) ? "Beca 50%" : "Regular";
            const std::string tipo = (i % 2 == 0) ? "Grado Bachiller" : "Matricula";
            lote.push_back(TramiteFactory::crearTramite(tipo, cod, dni, "Estudiante", mod, urg, "Pendiente"));
        }

        const auto r1 = AuditoriaConcurrente::auditarLote(lote, 1);
        const auto r2 = AuditoriaConcurrente::auditarLote(lote, 2);
        const auto r4 = AuditoriaConcurrente::auditarLote(lote, 4);

        QCOMPARE(r2.totalAuditados, r1.totalAuditados);
        QCOMPARE(r4.totalAuditados, r1.totalAuditados);
        QCOMPARE(r2.prioritariosPendientes, r1.prioritariosPendientes);
        QCOMPARE(r4.prioritariosPendientes, r1.prioritariosPendientes);
        QCOMPARE(r2.recaudacionTotal, r1.recaudacionTotal);
        QCOMPARE(r4.recaudacionTotal, r1.recaudacionTotal);
        QCOMPARE(r2.firmaIntegridad, r1.firmaIntegridad);
        QCOMPARE(r4.firmaIntegridad, r1.firmaIntegridad);
    }
};

QTEST_GUILESS_MAIN(TestsSgTe)
#include "tst_sgte.moc"
