#include "TramiteFactory.h"

std::shared_ptr<Tramite> TramiteFactory::crearTramite(const std::string& tipo,
                                                      const std::string& codigo,
                                                      const std::string& dni,
                                                      const std::string& nombre,
                                                      const std::string& estado) {
    if (tipo == "Matricula") {
        return std::make_shared<TramiteMatricula>(codigo, dni, nombre, estado);
    }
    if (tipo == "Carta Practicas") {
        return std::make_shared<TramiteCartaPracticas>(codigo, dni, nombre, estado);
    }
    if (tipo == "Grado Bachiller") {
        return std::make_shared<TramiteGradoBachiller>(codigo, dni, nombre, estado);
    }
    throw ExcepcionValidacion("Tipo de tramite no reconocido: " + tipo);
}
