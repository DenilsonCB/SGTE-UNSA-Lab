#include "AuditoriaConcurrente.h"
#include <algorithm>
#include <thread>

std::uint64_t AuditoriaConcurrente::calcularFirmaExpediente(const Tramite& tramite) {
    const std::string registro = tramite.serializarCSV();
    std::uint64_t hash = 14695981039346656037ULL;
    // Doble verificacion determinista de integridad sobre el registro serializado
    for (int ronda = 0; ronda < 120; ++ronda) {
        for (unsigned char c : registro) {
            hash ^= static_cast<std::uint64_t>(c + ronda);
            hash *= 1099511628211ULL;
        }
    }
    return hash;
}

ResultadoAuditoria AuditoriaConcurrente::auditarLote(
    const std::vector<std::shared_ptr<Tramite>>& tramites,
    int numHilos) {
    ResultadoAuditoria total;
    const int n = static_cast<int>(tramites.size());
    if (n == 0) {
        return total;
    }

    const int hilosEfectivos = std::max(1, std::min(numHilos, n));
    if (hilosEfectivos == 1) {
        EvaluadorPrioridadFunctor esPrioritario;
        for (const auto& t : tramites) {
            if (!t) {
                continue;
            }
            ++total.totalAuditados;
            if (esPrioritario(t)) {
                ++total.prioritariosPendientes;
            }
            total.recaudacionTotal += t->calcularCostoFinal();
            total.firmaIntegridad ^= calcularFirmaExpediente(*t);
        }
        return total;
    }

    std::vector<ResultadoAuditoria> parciales(static_cast<std::size_t>(hilosEfectivos));
    std::vector<std::thread> trabajadores;
    trabajadores.reserve(static_cast<std::size_t>(hilosEfectivos));

    const int bloque = (n + hilosEfectivos - 1) / hilosEfectivos;
    for (int h = 0; h < hilosEfectivos; ++h) {
        const int inicio = h * bloque;
        const int fin = std::min(n, inicio + bloque);
        if (inicio >= fin) {
            break;
        }
        trabajadores.emplace_back([&tramites, &parciales, h, inicio, fin]() {
            EvaluadorPrioridadFunctor esPrioritario;
            ResultadoAuditoria local;
            for (int i = inicio; i < fin; ++i) {
                const auto& t = tramites[static_cast<std::size_t>(i)];
                if (!t) {
                    continue;
                }
                ++local.totalAuditados;
                if (esPrioritario(t)) {
                    ++local.prioritariosPendientes;
                }
                local.recaudacionTotal += t->calcularCostoFinal();
                local.firmaIntegridad ^= calcularFirmaExpediente(*t);
            }
            parciales[static_cast<std::size_t>(h)] = local;
        });
    }

    for (auto& th : trabajadores) {
        th.join();
    }

    for (const auto& p : parciales) {
        total.totalAuditados += p.totalAuditados;
        total.prioritariosPendientes += p.prioritariosPendientes;
        total.recaudacionTotal += p.recaudacionTotal;
        total.firmaIntegridad ^= p.firmaIntegridad;
    }
    return total;
}
