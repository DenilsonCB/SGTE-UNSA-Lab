#ifndef HILO_PROCESADOR_LAB11_H
#define HILO_PROCESADOR_LAB11_H

#include <QString>
#include <QThread>
#include <memory>
#include <string>
#include <vector>
#include "AuditoriaConcurrente.h"
#include "modelo/Tramite.h"

class HiloProcesador : public QThread {
    Q_OBJECT

private:
    std::vector<std::shared_ptr<Tramite>> snapshotTramites_;
    std::string rutaReporte_;

public:
    HiloProcesador(std::vector<std::shared_ptr<Tramite>> tramites,
                   std::string rutaReporte,
                   QObject* parent = nullptr);

signals:
    void progresoActualizado(int porcentaje, const QString& detalle);
    void procesamientoFinalizado(const QString& resumenFinal);

protected:
    void run() override;
};

#endif // HILO_PROCESADOR_LAB11_H
