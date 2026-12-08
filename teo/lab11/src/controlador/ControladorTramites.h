#ifndef CONTROLADOR_TRAMITES_LAB11_H
#define CONTROLADOR_TRAMITES_LAB11_H

#include <QObject>
#include <QString>
#include <memory>
#include <string>
#include <vector>
#include "modelo/Repositorio.h"
#include "modelo/Tramite.h"

class ControladorTramites : public QObject {
    Q_OBJECT

private:
    Repositorio<Tramite> repositorio_;
    std::string rutaCsv_;
    int contadorAutogenerado_ = 100;

    static std::string aMinusculas(std::string texto);
    void cargarDatosIniciales();
    void persistirSiAplica() const;

public:
    explicit ControladorTramites(std::string rutaCsv = ConfiguracionUNSA::instancia().getRutaArchivo(),
                                 bool cargarSemillaSiVacio = true,
                                 QObject* parent = nullptr);

    QString generarSiguienteCodigo();

    bool registrarTramite(const QString& codigo,
                          const QString& tipo,
                          const QString& dni,
                          const QString& nombre,
                          const QString& modalidadTasa,
                          bool urgente);

    bool cambiarEstado(const QString& codigo, const QString& nuevoEstado);
    bool eliminarTramite(const QString& codigo);
    void ordenarPorPrioridad();

    std::vector<std::shared_ptr<const Tramite>> obtenerFiltrados(const QString& textoBusqueda,
                                                                 const QString& filtroEstado) const;
    std::vector<std::shared_ptr<const Tramite>> obtenerTodosLectura() const;
    std::vector<std::shared_ptr<Tramite>> crearSnapshotAuditoria() const;

    int contarTotal() const;
    int contarPendientes() const;
    int contarUrgentes() const;
    double obtenerRecaudacionTotal() const;

signals:
    void tramitesActualizados();
    void errorOcurrido(const QString& mensaje);
};

#endif // CONTROLADOR_TRAMITES_LAB11_H
