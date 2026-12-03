#include "ControladorTramites.h"
#include <algorithm>

ControladorTramites::ControladorTramites(std::string rutaCsv, QObject* parent)
    : QObject(parent), rutaCsv_(std::move(rutaCsv)) {
    if (!rutaCsv_.empty()) {
        try {
            repositorio_.cargarDesdeCSV(rutaCsv_);
            for (const auto& t : repositorio_.obtenerTodos()) {
                const std::string& cod = t->getCodigo();
                if (cod.rfind("EXP-", 0) == 0) {
                    try {
                        int n = std::stoi(cod.substr(4));
                        contadorCodigo_ = std::max(contadorCodigo_, n);
                    } catch (...) {
                    }
                }
            }
        } catch (const ExcepcionTramite&) {
        }
    }
}

QString ControladorTramites::generarSiguienteCodigo() {
    ++contadorCodigo_;
    return QString("EXP-%1").arg(contadorCodigo_);
}

bool ControladorTramites::registrarTramite(const QString& codigo,
                                           const QString& tipo,
                                           const QString& dni,
                                           const QString& nombre) {
    try {
        auto tramite = TramiteFactory::crearTramite(
            tipo.trimmed().toStdString(),
            codigo.trimmed().toStdString(),
            dni.trimmed().toStdString(),
            nombre.trimmed().toStdString()
        );
        repositorio_.agregar(std::move(tramite));
        if (!rutaCsv_.empty()) {
            repositorio_.guardarEnCSV(rutaCsv_);
        }
        emit tramitesActualizados();
        return true;
    } catch (const ExcepcionTramite& ex) {
        emit errorOcurrido(QString::fromStdString(ex.what()));
        return false;
    }
}

std::vector<std::shared_ptr<const Tramite>> ControladorTramites::buscar(const QString& texto) const {
    auto encontrados = repositorio_.buscar(texto.trimmed().toStdString());
    std::vector<std::shared_ptr<const Tramite>> lectura;
    lectura.reserve(encontrados.size());
    for (const auto& item : encontrados) {
        lectura.push_back(item);
    }
    return lectura;
}

std::vector<std::shared_ptr<const Tramite>> ControladorTramites::obtenerTodosLectura() const {
    const auto& todos = repositorio_.obtenerTodos();
    std::vector<std::shared_ptr<const Tramite>> lectura;
    lectura.reserve(todos.size());
    for (const auto& item : todos) {
        lectura.push_back(item);
    }
    return lectura;
}

int ControladorTramites::contarTotal() const {
    return static_cast<int>(repositorio_.tamano());
}
