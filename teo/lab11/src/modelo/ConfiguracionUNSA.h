#ifndef CONFIGURACION_UNSA_H
#define CONFIGURACION_UNSA_H

#include <string>

// Patron creacional Singleton (Meyer's Singleton, seguro en C++11+)
class ConfiguracionUNSA {
private:
    std::string semestreActivo_;
    std::string rutaArchivoPorDefecto_;

    ConfiguracionUNSA()
        : semestreActivo_("2026-B"), rutaArchivoPorDefecto_("tramites_unsa.csv") {}

public:
    ConfiguracionUNSA(const ConfiguracionUNSA&) = delete;
    ConfiguracionUNSA& operator=(const ConfiguracionUNSA&) = delete;

    static ConfiguracionUNSA& instancia() {
        static ConfiguracionUNSA unicaInstancia;
        return unicaInstancia;
    }

    const std::string& getSemestreActivo() const { return semestreActivo_; }
    const std::string& getRutaArchivo() const { return rutaArchivoPorDefecto_; }
    void setSemestreActivo(std::string semestre) { semestreActivo_ = std::move(semestre); }
};

#endif // CONFIGURACION_UNSA_H
