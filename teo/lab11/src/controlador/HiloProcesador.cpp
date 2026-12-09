#include "HiloProcesador.h"
#include <fstream>
#include <iomanip>

HiloProcesador::HiloProcesador(std::vector<std::shared_ptr<Tramite>> tramites,
                               std::string rutaReporte,
                               QObject* parent)
    : QThread(parent),
      snapshotTramites_(std::move(tramites)),
      rutaReporte_(std::move(rutaReporte)) {}

void HiloProcesador::run() {
    std::ofstream reporte(rutaReporte_, std::ios::out | std::ios::trunc);
    if (!reporte.is_open()) {
        emit procesamientoFinalizado(
            "No se pudo generar el archivo de reporte: " + QString::fromStdString(rutaReporte_));
        return;
    }

    reporte << "===============================================================\n";
    reporte << "   REPORTE DE AUDITORIA Y LIQUIDACION DE EXPEDIENTES - UNSA    \n";
    reporte << "   Semestre Academico: " << ConfiguracionUNSA::instancia().getSemestreActivo() << "\n";
    reporte << "===============================================================\n\n";

    const int total = static_cast<int>(snapshotTramites_.size());
    if (total == 0) {
        emit progresoActualizado(100, "Sin expedientes para procesar.");
        emit procesamientoFinalizado("No hay expedientes registrados.");
        return;
    }

    int prioritariosPendientes = 0;
    double recaudacionTotal = 0.0;
    EvaluadorPrioridadFunctor esPrioritario;

    for (int i = 0; i < total; ++i) {
        if (isInterruptionRequested()) {
            reporte.close();
            emit procesamientoFinalizado("Auditoria interrumpida de forma segura.");
            return;
        }
        const auto& t = snapshotTramites_[static_cast<std::size_t>(i)];
        if (!t) {
            continue;
        }
        if (esPrioritario(t)) {
            ++prioritariosPendientes;
        }
        recaudacionTotal += t->calcularCostoFinal();
        reporte << (i + 1) << ". " << *t << "\n";

        QThread::msleep(60);

        const int porcentaje = ((i + 1) * 100) / total;
        const QString msg = QString("Verificando expediente %1 (%2/%3)...")
                                .arg(QString::fromStdString(t->getCodigo()))
                                .arg(i + 1)
                                .arg(total);
        emit progresoActualizado(porcentaje, msg);
    }

    reporte << "\n---------------------------------------------------------------\n";
    reporte << "Total de expedientes auditados : " << total << "\n";
    reporte << "Alertas de prioridad alta/urg. : " << prioritariosPendientes << "\n";
    reporte << "Liquidacion total acumulada    : S/ "
            << std::fixed << std::setprecision(2) << recaudacionTotal << "\n";
    reporte.close();

    const QString resumen = QString("Auditoria completada en hilo secundario: %1 expedientes, %2 prioritarios pendientes. Archivo generado: %3")
                                .arg(total)
                                .arg(prioritariosPendientes)
                                .arg(QString::fromStdString(rutaReporte_));
    emit procesamientoFinalizado(resumen);
}
