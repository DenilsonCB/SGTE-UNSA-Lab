#include <chrono>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <memory>
#include <string>
#include <vector>
#include "controlador/AuditoriaConcurrente.h"
#include "modelo/Tramite.h"

namespace {

std::vector<std::shared_ptr<Tramite>> generarLoteSintetico(int n) {
    std::vector<std::shared_ptr<Tramite>> lote;
    lote.reserve(static_cast<std::size_t>(n));
    for (int i = 0; i < n; ++i) {
        const std::string codigo = "EXP-" + std::to_string(100000 + i);
        const std::string dni = std::to_string(70000000 + (i % 9000000));
        const std::string tipo = (i % 3 == 0) ? "Grado Bachiller"
                                 : (i % 3 == 1) ? "Matricula"
                                                : "Carta Practicas";
        const std::string modalidad = (i % 5 == 0) ? "Exonerado"
                                      : (i % 2 == 0) ? "Beca 50%"
                                                     : "Regular";
        const bool urgente = (i % 4 == 0);
        const std::string estado = (i % 7 == 0) ? "Atendido" : "Pendiente";
        lote.push_back(TramiteFactory::crearTramite(
            tipo, codigo, dni, "Estudiante Sintetico", modalidad, urgente, estado));
    }
    return lote;
}

} // namespace

int main() {
    const std::vector<int> tamanos = {1000, 5000, 20000, 50000};
    const std::vector<int> hilos = {1, 2, 4};
    const int repeticiones = 10;

    std::filesystem::path dirDatos = std::filesystem::path(SGTE_LAB11_SOURCE_DIR) / "experimentos" / "datos";
    std::filesystem::create_directories(dirDatos);
    const std::filesystem::path rutaCsv = dirDatos / "resultados_auditoria.csv";

    std::ofstream csv(rutaCsv, std::ios::out | std::ios::trunc);
    if (!csv.is_open()) {
        std::cerr << "Error al abrir CSV de salida: " << rutaCsv << "\n";
        return 1;
    }

    csv << "n_expedientes,hilos,repeticion,tiempo_us,auditados,prioritarios,recaudacion_soles,invariante_ok\n";

    std::cout << "Ejecutando experimento de auditoria concurrente...\n";
    for (int n : tamanos) {
        const auto lote = generarLoteSintetico(n);
        const auto referencia = AuditoriaConcurrente::auditarLote(lote, 1);

        for (int h : hilos) {
            // Corrida de calentamiento fuera de medicion
            volatile auto warmup = AuditoriaConcurrente::auditarLote(lote, h).totalAuditados;
            (void)warmup;

            double sumaUs = 0.0;
            for (int r = 1; r <= repeticiones; ++r) {
                const auto t0 = std::chrono::steady_clock::now();
                const auto res = AuditoriaConcurrente::auditarLote(lote, h);
                const auto t1 = std::chrono::steady_clock::now();

                const long long us = std::chrono::duration_cast<std::chrono::microseconds>(t1 - t0).count();
                const bool invarianteOk =
                    (res.totalAuditados == referencia.totalAuditados) &&
                    (res.prioritariosPendientes == referencia.prioritariosPendientes) &&
                    (std::abs(res.recaudacionTotal - referencia.recaudacionTotal) < 1e-6) &&
                    (res.firmaIntegridad == referencia.firmaIntegridad);

                if (!invarianteOk) {
                    std::cerr << "Invariante violado en N=" << n << " hilos=" << h << "\n";
                    return 2;
                }

                sumaUs += static_cast<double>(us);
                csv << n << "," << h << "," << r << "," << us << ","
                    << res.totalAuditados << "," << res.prioritariosPendientes << ","
                    << std::fixed << std::setprecision(2) << res.recaudacionTotal << ","
                    << (invarianteOk ? 1 : 0) << "\n";
            }
            const double mediaMs = (sumaUs / repeticiones) / 1000.0;
            std::cout << "  N=" << std::setw(5) << n
                      << " | hilos=" << h
                      << " | media=" << std::fixed << std::setprecision(3) << mediaMs << " ms"
                      << " | invariante=OK\n";
        }
    }

    csv.close();
    std::cout << "Datos guardados en: " << rutaCsv.string() << "\n";
    return 0;
}
