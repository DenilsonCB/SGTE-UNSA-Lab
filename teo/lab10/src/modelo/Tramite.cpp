#include "Tramite.h"
#include <algorithm>
#include <cctype>
#include <iomanip>
#include <sstream>

void Tramite::validarCampos(const std::string& codigo,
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
                 std::string estado)
    : codigo_(std::move(codigo)),
      dniEstudiante_(std::move(dni)),
      nombreEstudiante_(std::move(nombre)),
      estado_(std::move(estado)),
      tasaBase_(tasaBase) {
    validarCampos(codigo_, dniEstudiante_, nombreEstudiante_);
}

void Tramite::setEstado(const std::string& nuevoEstado) {
    if (nuevoEstado.empty()) {
        throw ExcepcionValidacion("El estado no puede estar vacio.");
    }
    estado_ = nuevoEstado;
}

std::string Tramite::serializarCSV() const {
    std::ostringstream oss;
    oss << codigo_ << ";"
        << obtenerTipo() << ";"
        << dniEstudiante_ << ";"
        << nombreEstudiante_ << ";"
        << std::fixed << std::setprecision(2) << calcularCosto() << ";"
        << estado_;
    return oss.str();
}

TramiteMatricula::TramiteMatricula(std::string codigo,
                                   std::string dni,
                                   std::string nombre,
                                   std::string estado)
    : Tramite(std::move(codigo), std::move(dni), std::move(nombre), 45.00, std::move(estado)) {}

TramiteCartaPracticas::TramiteCartaPracticas(std::string codigo,
                                             std::string dni,
                                             std::string nombre,
                                             std::string estado)
    : Tramite(std::move(codigo), std::move(dni), std::move(nombre), 25.00, std::move(estado)) {}

TramiteGradoBachiller::TramiteGradoBachiller(std::string codigo,
                                             std::string dni,
                                             std::string nombre,
                                             std::string estado)
    : Tramite(std::move(codigo), std::move(dni), std::move(nombre), 120.00, std::move(estado)) {}
