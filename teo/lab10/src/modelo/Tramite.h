#ifndef TRAMITE_LAB10_H
#define TRAMITE_LAB10_H

#include <string>
#include "Excepciones.h"

class Tramite {
protected:
    std::string codigo_;
    std::string dniEstudiante_;
    std::string nombreEstudiante_;
    std::string estado_;
    double tasaBase_;

    static void validarCampos(const std::string& codigo,
                              const std::string& dni,
                              const std::string& nombre);

public:
    Tramite(std::string codigo,
            std::string dni,
            std::string nombre,
            double tasaBase,
            std::string estado = "Pendiente");

    virtual ~Tramite() = default;

    virtual std::string obtenerTipo() const = 0;
    virtual double calcularCosto() const = 0;

    const std::string& getCodigo() const { return codigo_; }
    const std::string& getDni() const { return dniEstudiante_; }
    const std::string& getNombre() const { return nombreEstudiante_; }
    const std::string& getEstado() const { return estado_; }
    double getTasaBase() const { return tasaBase_; }

    void setEstado(const std::string& nuevoEstado);
    std::string serializarCSV() const;
};

class TramiteMatricula : public Tramite {
public:
    TramiteMatricula(std::string codigo,
                     std::string dni,
                     std::string nombre,
                     std::string estado = "Pendiente");

    std::string obtenerTipo() const override { return "Matricula"; }
    double calcularCosto() const override { return tasaBase_; }
};

class TramiteCartaPracticas : public Tramite {
public:
    TramiteCartaPracticas(std::string codigo,
                          std::string dni,
                          std::string nombre,
                          std::string estado = "Pendiente");

    std::string obtenerTipo() const override { return "Carta Practicas"; }
    double calcularCosto() const override { return tasaBase_; }
};

class TramiteGradoBachiller : public Tramite {
public:
    TramiteGradoBachiller(std::string codigo,
                          std::string dni,
                          std::string nombre,
                          std::string estado = "Pendiente");

    std::string obtenerTipo() const override { return "Grado Bachiller"; }
    double calcularCosto() const override { return tasaBase_; }
};

#endif // TRAMITE_LAB10_H
