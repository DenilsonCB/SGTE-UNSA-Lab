#include "Tramite.h"
#include <algorithm>
#include <cctype>
#include <iomanip>
#include <sstream>

void Tramite::validarInvariantes(const std::string& codigo,
                                 const std::string& dni,
                                 const std::string& nombre) {
    if (codigo.empty()) {
        throw ExcepcionValidacion("El codigo de expediente es obligatorio.");
    }
    if (dni.size() != 8 || !std::all_of(dni.begin(), dni.end(), [](unsigned char c) {
            return std::isdigit(c) != 0;
        })) {
        throw ExcepcionValidacion("El DNI debe contener exactamente 8 digitos numericos.");
    }
    if (nombre.empty()) {
        throw ExcepcionValidacion("El nombre del estudiante es obligatorio.");
    }
}

Tramite::Tramite(std::string codigo,
                 std::string dni,
                 std::string nombre,
                 double tasaBase,
                 std::shared_ptr<IEstrategiaTasa> estrategia,
                 std::string estado)
    : codigo_(std::move(codigo)),
      dniEstudiante_(std::move(dni)),
      nombreEstudiante_(std::move(nombre)),
      estado_(std::move(estado)),
      tasaBase_(tasaBase),
      estrategiaTasa_(std::move(estrategia)) {
    validarInvariantes(codigo_, dniEstudiante_, nombreEstudiante_);
    if (!estrategiaTasa_) {
        estrategiaTasa_ = std::make_shared<EstrategiaTasaRegular>();
    }
}

void Tramite::setEstado(const std::string& nuevoEstado) {
    if (nuevoEstado.empty()) {
        throw ExcepcionValidacion("El estado no puede quedar vacio.");
    }
    estado_ = nuevoEstado;
}

void Tramite::setEstrategiaTasa(std::shared_ptr<IEstrategiaTasa> nuevaEstrategia) {
    if (!nuevaEstrategia) {
        throw ExcepcionValidacion("La estrategia de tasa no puede ser nula.");
    }
    estrategiaTasa_ = std::move(nuevaEstrategia);
}

std::string Tramite::serializarCSV() const {
    std::ostringstream oss;
    oss << codigo_ << ";"
        << obtenerTipo() << ";"
        << dniEstudiante_ << ";"
        << nombreEstudiante_ << ";"
        << getModalidadTasa() << ";"
        << (esUrgente() ? "SI" : "NO") << ";"
        << std::fixed << std::setprecision(2) << calcularCostoFinal() << ";"
        << estado_;
    return oss.str();
}

std::ostream& operator<<(std::ostream& os, const Tramite& t) {
    os << "[" << t.getCodigo() << "] " << t.obtenerTipo()
       << " | DNI: " << t.getDni()
       << " | Estudiante: " << t.getNombre()
       << " | Modalidad: " << t.getModalidadTasa()
       << " | Costo: S/ " << std::fixed << std::setprecision(2) << t.calcularCostoFinal()
       << " | Estado: " << t.getEstado();
    return os;
}

TramiteMatricula::TramiteMatricula(std::string codigo,
                                   std::string dni,
                                   std::string nombre,
                                   std::shared_ptr<IEstrategiaTasa> estrategia,
                                   std::string estado)
    : Tramite(std::move(codigo), std::move(dni), std::move(nombre), 45.00, std::move(estrategia), std::move(estado)) {}

double TramiteMatricula::calcularCostoFinal() const {
    return estrategiaTasa_->calcularMonto(tasaBase_);
}

TramiteCartaPracticas::TramiteCartaPracticas(std::string codigo,
                                             std::string dni,
                                             std::string nombre,
                                             std::shared_ptr<IEstrategiaTasa> estrategia,
                                             std::string estado)
    : Tramite(std::move(codigo), std::move(dni), std::move(nombre), 25.00, std::move(estrategia), std::move(estado)) {}

double TramiteCartaPracticas::calcularCostoFinal() const {
    return estrategiaTasa_->calcularMonto(tasaBase_);
}

TramiteGradoBachiller::TramiteGradoBachiller(std::string codigo,
                                             std::string dni,
                                             std::string nombre,
                                             std::shared_ptr<IEstrategiaTasa> estrategia,
                                             std::string estado)
    : Tramite(std::move(codigo), std::move(dni), std::move(nombre), 120.00, std::move(estrategia), std::move(estado)) {}

double TramiteGradoBachiller::calcularCostoFinal() const {
    return estrategiaTasa_->calcularMonto(tasaBase_);
}

TramiteUrgenteDecorator::TramiteUrgenteDecorator(std::shared_ptr<Tramite> tramite)
    : Tramite(tramite ? tramite->getCodigo() : "",
              tramite ? tramite->getDni() : "",
              tramite ? tramite->getNombre() : "",
              tramite ? tramite->getTasaBase() : 0.0,
              nullptr,
              tramite ? tramite->getEstado() : "Pendiente"),
      tramiteEnvuelto_(std::move(tramite)) {
    if (!tramiteEnvuelto_) {
        throw ExcepcionValidacion("No se puede decorar un tramite nulo.");
    }
    estrategiaTasa_ = TramiteFactory::crearEstrategia(tramiteEnvuelto_->getModalidadTasa());
}

std::string TramiteUrgenteDecorator::obtenerTipo() const {
    return tramiteEnvuelto_->obtenerTipo() + " [URGENTE]";
}

double TramiteUrgenteDecorator::calcularCostoFinal() const {
    return tramiteEnvuelto_->calcularCostoFinal() + RECARGO_URGENCIA;
}

void TramiteUrgenteDecorator::setEstado(const std::string& nuevoEstado) {
    tramiteEnvuelto_->setEstado(nuevoEstado);
    estado_ = nuevoEstado;
}

void TramiteUrgenteDecorator::setEstrategiaTasa(std::shared_ptr<IEstrategiaTasa> nuevaEstrategia) {
    tramiteEnvuelto_->setEstrategiaTasa(nuevaEstrategia);
    estrategiaTasa_ = std::move(nuevaEstrategia);
}

std::string TramiteUrgenteDecorator::serializarCSV() const {
    std::ostringstream oss;
    oss << tramiteEnvuelto_->getCodigo() << ";"
        << tramiteEnvuelto_->obtenerTipo() << ";"
        << tramiteEnvuelto_->getDni() << ";"
        << tramiteEnvuelto_->getNombre() << ";"
        << tramiteEnvuelto_->getModalidadTasa() << ";"
        << "SI;"
        << std::fixed << std::setprecision(2) << calcularCostoFinal() << ";"
        << tramiteEnvuelto_->getEstado();
    return oss.str();
}

std::shared_ptr<IEstrategiaTasa> TramiteFactory::crearEstrategia(const std::string& nombreModalidad) {
    if (nombreModalidad == "Beca 50%") {
        return std::make_shared<EstrategiaTasaBeca>();
    }
    if (nombreModalidad == "Exonerado") {
        return std::make_shared<EstrategiaTasaExonerado>();
    }
    return std::make_shared<EstrategiaTasaRegular>();
}

std::shared_ptr<Tramite> TramiteFactory::crearTramite(const std::string& tipo,
                                                      const std::string& codigo,
                                                      const std::string& dni,
                                                      const std::string& nombre,
                                                      const std::string& modalidadTasa,
                                                      bool urgente,
                                                      const std::string& estado) {
    auto estrategia = crearEstrategia(modalidadTasa);
    std::shared_ptr<Tramite> base;

    if (tipo == "Matricula") {
        base = std::make_shared<TramiteMatricula>(codigo, dni, nombre, estrategia, estado);
    } else if (tipo == "Carta Practicas") {
        base = std::make_shared<TramiteCartaPracticas>(codigo, dni, nombre, estrategia, estado);
    } else if (tipo == "Grado Bachiller") {
        base = std::make_shared<TramiteGradoBachiller>(codigo, dni, nombre, estrategia, estado);
    } else {
        throw ExcepcionValidacion("Tipo de tramite no reconocido: " + tipo);
    }

    if (urgente) {
        return std::make_shared<TramiteUrgenteDecorator>(std::move(base));
    }
    return base;
}
