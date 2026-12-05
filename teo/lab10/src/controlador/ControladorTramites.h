#ifndef CONTROLADOR_TRAMITES_LAB10_H
#define CONTROLADOR_TRAMITES_LAB10_H

#include <QObject>
#include <QString>
#include <memory>
#include <string>
#include <vector>
#include "modelo/RepositorioTramites.h"
#include "modelo/Tramite.h"
#include "modelo/TramiteFactory.h"

class ControladorTramites : public QObject {
    Q_OBJECT

private:
    RepositorioTramites repositorio_;
    std::string rutaCsv_;
    int contadorCodigo_ = 100;

public:
    explicit ControladorTramites(std::string rutaCsv = "tramites_prototipo.csv",
                                 QObject* parent = nullptr);

    QString generarSiguienteCodigo();
    bool registrarTramite(const QString& codigo,
                          const QString& tipo,
                          const QString& dni,
                          const QString& nombre);

    std::vector<std::shared_ptr<const Tramite>> buscar(const QString& texto) const;
    std::vector<std::shared_ptr<const Tramite>> obtenerTodosLectura() const;
    int contarTotal() const;

signals:
    void tramitesActualizados();
    void errorOcurrido(const QString& mensaje);
};

#endif // CONTROLADOR_TRAMITES_LAB10_H
