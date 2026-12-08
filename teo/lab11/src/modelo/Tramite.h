#ifndef TRAMITE_LAB11_H
#define TRAMITE_LAB11_H

#include <iostream>
#include <memory>
#include <string>
#include "ConfiguracionUNSA.h"
#include "EstrategiaTasa.h"
#include "Excepciones.h"

class Tramite {
protected:
    std::string codigo_;
    std::string dniEstudiante_;
    std::string nombreEstudiante_;
    std::string estado_;
    double tasaBase_;
    std::shared_ptr<IEstrategiaTasa> estrategiaTasa_;

    static void validarInvariantes(const std::string& codigo,
                                   const std::string& dni,
                                   const std::string& nombre);

public:
    Tramite(std::string codigo,
            std::string dni,
            std::string nombre,
            double tasaBase,
            std::shared_ptr<IEstrategiaTasa> estrategia,
            std::string estado = "Pendiente");

    virtual ~Tramite() = default;

    virtual std::string obtenerTipo() const = 0;
    virtual double calcularCostoFinal() const = 0;
    virtual int obtenerPrioridad() const = 0; // 0 = Urgente, 1 = Alta, 2 = Media, 3 = Normal
    virtual bool esUrgente() const { return false; }

    const std::string& getCodigo() const { return codigo_; }
    const std::string& getDni() const { return dniEstudiante_; }
    const std::string& getNombre() const { return nombreEstudiante_; }
    const std::string& getEstado() const { return estado_; }
    double getTasaBase() const { return tasaBase_; }
    std::string getModalidadTasa() const {
        return estrategiaTasa_ ? estrategiaTasa_->obtenerNombreModalidad() : "Regular";
    }

    virtual void setEstado(const std::string& nuevoEstado);
    virtual void setEstrategiaTasa(std::shared_ptr<IEstrategiaTasa> nuevaEstrategia);

    virtual std::string serializarCSV() const;

    bool operator<(const Tramite& otro) const {
        if (this->obtenerPrioridad() != otro.obtenerPrioridad()) {
            return this->obtenerPrioridad() < otro.obtenerPrioridad();
        }
        return this->codigo_ < otro.codigo_;
    }

    bool operator==(const Tramite& otro) const {
        return this->codigo_ == otro.codigo_;
    }

    friend std::ostream& operator<<(std::ostream& os, const Tramite& t);
};

class TramiteMatricula : public Tramite {
public:
    TramiteMatricula(std::string codigo,
                     std::string dni,
                     std::string nombre,
                     std::shared_ptr<IEstrategiaTasa> estrategia,
                     std::string estado = "Pendiente");

    std::string obtenerTipo() const override { return "Matricula"; }
    double calcularCostoFinal() const override;
    int obtenerPrioridad() const override { return 2; }
};

class TramiteCartaPracticas : public Tramite {
public:
    TramiteCartaPracticas(std::string codigo,
                          std::string dni,
                          std::string nombre,
                          std::shared_ptr<IEstrategiaTasa> estrategia,
                          std::string estado = "Pendiente");

    std::string obtenerTipo() const override { return "Carta Practicas"; }
    double calcularCostoFinal() const override;
    int obtenerPrioridad() const override { return 3; }
};

class TramiteGradoBachiller : public Tramite {
public:
    TramiteGradoBachiller(std::string codigo,
                          std::string dni,
                          std::string nombre,
                          std::shared_ptr<IEstrategiaTasa> estrategia,
                          std::string estado = "Pendiente");

    std::string obtenerTipo() const override { return "Grado Bachiller"; }
    double calcularCostoFinal() const override;
    int obtenerPrioridad() const override { return 1; }
};

// Patron estructural Decorator para expedientes con atencion urgente
class TramiteUrgenteDecorator : public Tramite {
private:
    std::shared_ptr<Tramite> tramiteEnvuelto_;
    static constexpr double RECARGO_URGENCIA = 20.0;

public:
    explicit TramiteUrgenteDecorator(std::shared_ptr<Tramite> tramite);

    std::string obtenerTipo() const override;
    double calcularCostoFinal() const override;
    int obtenerPrioridad() const override { return 0; }
    bool esUrgente() const override { return true; }
    void setEstado(const std::string& nuevoEstado) override;
    void setEstrategiaTasa(std::shared_ptr<IEstrategiaTasa> nuevaEstrategia) override;
    std::string serializarCSV() const override;
};

// Patron creacional Factory Method
class TramiteFactory {
public:
    static std::shared_ptr<IEstrategiaTasa> crearEstrategia(const std::string& nombreModalidad);

    static std::shared_ptr<Tramite> crearTramite(const std::string& tipo,
                                                 const std::string& codigo,
                                                 const std::string& dni,
                                                 const std::string& nombre,
                                                 const std::string& modalidadTasa,
                                                 bool urgente = false,
                                                 const std::string& estado = "Pendiente");
};

#endif // TRAMITE_LAB11_H
