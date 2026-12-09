#ifndef AUDITORIA_CONCURRENTE_H
#define AUDITORIA_CONCURRENTE_H

#include <cstdint>
#include <memory>
#include <vector>
#include "modelo/Tramite.h"

struct EvaluadorPrioridadFunctor {
    bool operator()(const std::shared_ptr<Tramite>& t) const {
        return t && t->obtenerPrioridad() <= 1 && t->getEstado() != "Atendido";
    }
};

struct ResultadoAuditoria {
    int totalAuditados = 0;
    int prioritariosPendientes = 0;
    double recaudacionTotal = 0.0;
    std::uint64_t firmaIntegridad = 0;
};

class AuditoriaConcurrente {
public:
    static std::uint64_t calcularFirmaExpediente(const Tramite& tramite);

    static ResultadoAuditoria auditarLote(const std::vector<std::shared_ptr<Tramite>>& tramites,
                                          int numHilos);
};

#endif // AUDITORIA_CONCURRENTE_H
