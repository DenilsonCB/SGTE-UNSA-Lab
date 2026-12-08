#ifndef EXCEPCIONES_LAB11_H
#define EXCEPCIONES_LAB11_H

#include <stdexcept>
#include <string>

class ExcepcionTramite : public std::runtime_error {
public:
    explicit ExcepcionTramite(const std::string& mensaje)
        : std::runtime_error(mensaje) {}
};

class ExcepcionValidacion : public ExcepcionTramite {
public:
    explicit ExcepcionValidacion(const std::string& detalle)
        : ExcepcionTramite("Validacion de expediente: " + detalle) {}
};

class ExcepcionPersistencia : public ExcepcionTramite {
public:
    explicit ExcepcionPersistencia(const std::string& ruta)
        : ExcepcionTramite("No se pudo acceder al archivo de persistencia: " + ruta) {}
};

#endif // EXCEPCIONES_LAB11_H
