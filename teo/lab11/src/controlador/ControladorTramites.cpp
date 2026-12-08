#include "ControladorTramites.h"
#include <algorithm>
#include <cctype>
#include <fstream>
#include <sstream>

std::string ControladorTramites::aMinusculas(std::string texto) {
    std::transform(texto.begin(), texto.end(), texto.begin(),
                   [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return texto;
}

ControladorTramites::ControladorTramites(std::string rutaCsv,
                                         bool cargarSemillaSiVacio,
                                         QObject* parent)
    : QObject(parent), rutaCsv_(std::move(rutaCsv)) {
    cargarDatosIniciales();
    if (cargarSemillaSiVacio && repositorio_.tamano() == 0) {
        try {
            repositorio_.agregar(TramiteFactory::crearTramite(
                "Grado Bachiller", generarSiguienteCodigo().toStdString(), "72849103",
                "Choquehuanca Bedoya Brayan", "Beca 50%", true, "En Revision"));
            repositorio_.agregar(TramiteFactory::crearTramite(
                "Carta Practicas", generarSiguienteCodigo().toStdString(), "74102938",
                "Callo Ccagiavilca Kevin", "Regular", false, "Pendiente"));
            repositorio_.agregar(TramiteFactory::crearTramite(
                "Matricula", generarSiguienteCodigo().toStdString(), "71928374",
                "Ticona Saure Jose Maria", "Exonerado", false, "Atendido"));
            repositorio_.agregar(TramiteFactory::crearTramite(
                "Grado Bachiller", generarSiguienteCodigo().toStdString(), "75647382",
                "Zeballos Paredes Luis", "Regular", false, "Pendiente"));
            repositorio_.agregar(TramiteFactory::crearTramite(
                "Carta Practicas", generarSiguienteCodigo().toStdString(), "76019283",
                "Flores Condori Camila", "Beca 50%", true, "Pendiente"));
            persistirSiAplica();
        } catch (const ExcepcionTramite&) {
        }
    }
}

void ControladorTramites::persistirSiAplica() const {
    if (!rutaCsv_.empty()) {
        repositorio_.guardarEnCSV(rutaCsv_);
    }
}

void ControladorTramites::cargarDatosIniciales() {
    if (rutaCsv_.empty()) {
        return;
    }
    std::ifstream archivo(rutaCsv_);
    if (!archivo.is_open()) {
        return;
    }
    std::string linea;
    std::getline(archivo, linea);
    while (std::getline(archivo, linea)) {
        if (!linea.empty() && linea.back() == '\r') {
            linea.pop_back();
        }
        if (linea.empty()) {
            continue;
        }
        std::stringstream ss(linea);
        std::string codigo, tipo, dni, nombre, modalidad, urgStr, costoStr, estado;
        std::getline(ss, codigo, ';');
        std::getline(ss, tipo, ';');
        std::getline(ss, dni, ';');
        std::getline(ss, nombre, ';');
        std::getline(ss, modalidad, ';');
        std::getline(ss, urgStr, ';');
        std::getline(ss, costoStr, ';');
        std::getline(ss, estado, ';');
        if (estado.empty()) {
            estado = "Pendiente";
        }
        try {
            auto t = TramiteFactory::crearTramite(tipo, codigo, dni, nombre, modalidad, urgStr == "SI", estado);
            repositorio_.agregar(std::move(t));
            if (codigo.rfind("EXP-", 0) == 0) {
                try {
                    int num = std::stoi(codigo.substr(4));
                    contadorAutogenerado_ = std::max(contadorAutogenerado_, num);
                } catch (...) {
                    ++contadorAutogenerado_;
                }
            } else {
                ++contadorAutogenerado_;
            }
        } catch (const ExcepcionTramite&) {
        }
    }
}

QString ControladorTramites::generarSiguienteCodigo() {
    ++contadorAutogenerado_;
    return QString("EXP-%1").arg(contadorAutogenerado_);
}

bool ControladorTramites::registrarTramite(const QString& codigo,
                                           const QString& tipo,
                                           const QString& dni,
                                           const QString& nombre,
                                           const QString& modalidadTasa,
                                           bool urgente) {
    try {
        auto tramite = TramiteFactory::crearTramite(
            tipo.trimmed().toStdString(),
            codigo.trimmed().toStdString(),
            dni.trimmed().toStdString(),
            nombre.trimmed().toStdString(),
            modalidadTasa.trimmed().toStdString(),
            urgente);
        repositorio_.agregar(std::move(tramite));
        persistirSiAplica();
        emit tramitesActualizados();
        return true;
    } catch (const ExcepcionTramite& ex) {
        emit errorOcurrido(QString::fromStdString(ex.what()));
        return false;
    }
}

bool ControladorTramites::cambiarEstado(const QString& codigo, const QString& nuevoEstado) {
    try {
        auto tramite = repositorio_.buscarPorCodigo(codigo.trimmed().toStdString());
        if (!tramite) {
            return false;
        }
        tramite->setEstado(nuevoEstado.trimmed().toStdString());
        persistirSiAplica();
        emit tramitesActualizados();
        return true;
    } catch (const ExcepcionTramite& ex) {
        emit errorOcurrido(QString::fromStdString(ex.what()));
        return false;
    }
}

bool ControladorTramites::eliminarTramite(const QString& codigo) {
    try {
        bool ok = repositorio_.eliminarPorCodigo(codigo.trimmed().toStdString());
        if (ok) {
            persistirSiAplica();
            emit tramitesActualizados();
        }
        return ok;
    } catch (const ExcepcionTramite& ex) {
        emit errorOcurrido(QString::fromStdString(ex.what()));
        return false;
    }
}

void ControladorTramites::ordenarPorPrioridad() {
    try {
        repositorio_.ordenarPorPrioridad();
        persistirSiAplica();
        emit tramitesActualizados();
    } catch (const ExcepcionTramite& ex) {
        emit errorOcurrido(QString::fromStdString(ex.what()));
    }
}

std::vector<std::shared_ptr<const Tramite>> ControladorTramites::obtenerFiltrados(
    const QString& textoBusqueda,
    const QString& filtroEstado) const {
    const std::string query = aMinusculas(textoBusqueda.trimmed().toStdString());
    const std::string estadoStr = filtroEstado.trimmed().toStdString();

    auto filtrados = repositorio_.filtrar([&query, &estadoStr](const std::shared_ptr<Tramite>& t) {
        bool coincideEstado = (estadoStr == "Todos") || (t->getEstado() == estadoStr);
        if (!coincideEstado) {
            return false;
        }
        if (query.empty()) {
            return true;
        }
        return aMinusculas(t->getCodigo()).find(query) != std::string::npos ||
               aMinusculas(t->getDni()).find(query) != std::string::npos ||
               aMinusculas(t->getNombre()).find(query) != std::string::npos ||
               aMinusculas(t->obtenerTipo()).find(query) != std::string::npos;
    });

    std::vector<std::shared_ptr<const Tramite>> lectura;
    lectura.reserve(filtrados.size());
    for (const auto& item : filtrados) {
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

std::vector<std::shared_ptr<Tramite>> ControladorTramites::crearSnapshotAuditoria() const {
    return repositorio_.obtenerTodos();
}

int ControladorTramites::contarTotal() const {
    return static_cast<int>(repositorio_.tamano());
}

int ControladorTramites::contarPendientes() const {
    return repositorio_.contarSegun([](const std::shared_ptr<Tramite>& t) {
        return t->getEstado() == "Pendiente";
    });
}

int ControladorTramites::contarUrgentes() const {
    return repositorio_.contarSegun([](const std::shared_ptr<Tramite>& t) {
        return t->esUrgente();
    });
}

double ControladorTramites::obtenerRecaudacionTotal() const {
    return repositorio_.calcularMontoTotal();
}
