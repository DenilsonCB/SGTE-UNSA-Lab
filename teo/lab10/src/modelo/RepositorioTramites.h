#ifndef REPOSITORIO_TRAMITES_LAB10_H
#define REPOSITORIO_TRAMITES_LAB10_H

#include <algorithm>
#include <cctype>
#include <fstream>
#include <memory>
#include <sstream>
#include <string>
#include <vector>
#include "Tramite.h"
#include "TramiteFactory.h"

class RepositorioTramites {
private:
    std::vector<std::shared_ptr<Tramite>> elementos_;

    static std::string aMinusculas(std::string texto) {
        std::transform(texto.begin(), texto.end(), texto.begin(),
                       [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
        return texto;
    }

public:
    void agregar(std::shared_ptr<Tramite> item) {
        if (!item) {
            throw ExcepcionValidacion("No se puede registrar un expediente nulo.");
        }
        auto it = std::find_if(elementos_.begin(), elementos_.end(),
                               [&item](const std::shared_ptr<Tramite>& actual) {
                                   return actual->getCodigo() == item->getCodigo();
                               });
        if (it != elementos_.end()) {
            throw ExcepcionValidacion("Codigo duplicado: " + item->getCodigo());
        }
        elementos_.push_back(std::move(item));
    }

    std::vector<std::shared_ptr<Tramite>> buscar(const std::string& texto) const {
        if (texto.empty()) {
            return elementos_;
        }
        const std::string consulta = aMinusculas(texto);
        std::vector<std::shared_ptr<Tramite>> resultado;
        std::copy_if(elementos_.begin(), elementos_.end(), std::back_inserter(resultado),
                     [&consulta](const std::shared_ptr<Tramite>& t) {
                         return aMinusculas(t->getCodigo()).find(consulta) != std::string::npos ||
                                aMinusculas(t->getDni()).find(consulta) != std::string::npos ||
                                aMinusculas(t->getNombre()).find(consulta) != std::string::npos ||
                                aMinusculas(t->obtenerTipo()).find(consulta) != std::string::npos;
                     });
        return resultado;
    }

    const std::vector<std::shared_ptr<Tramite>>& obtenerTodos() const {
        return elementos_;
    }

    std::size_t tamano() const {
        return elementos_.size();
    }

    void guardarEnCSV(const std::string& ruta) const {
        std::ofstream archivo(ruta, std::ios::out | std::ios::trunc);
        if (!archivo.is_open()) {
            throw ExcepcionPersistencia(ruta);
        }
        archivo << "CODIGO;TIPO;DNI;ESTUDIANTE;COSTO;ESTADO\n";
        for (const auto& t : elementos_) {
            archivo << t->serializarCSV() << "\n";
        }
        archivo.flush();
        if (!archivo) {
            throw ExcepcionPersistencia(ruta);
        }
    }

    void cargarDesdeCSV(const std::string& ruta) {
        std::ifstream archivo(ruta);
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
            std::string codigo, tipo, dni, nombre, costoStr, estado;
            std::getline(ss, codigo, ';');
            std::getline(ss, tipo, ';');
            std::getline(ss, dni, ';');
            std::getline(ss, nombre, ';');
            std::getline(ss, costoStr, ';');
            std::getline(ss, estado, ';');
            if (estado.empty()) {
                estado = "Pendiente";
            }
            auto t = TramiteFactory::crearTramite(tipo, codigo, dni, nombre, estado);
            agregar(t);
        }
    }
};

#endif // REPOSITORIO_TRAMITES_LAB10_H
