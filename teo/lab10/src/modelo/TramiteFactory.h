#ifndef TRAMITE_FACTORY_LAB10_H
#define TRAMITE_FACTORY_LAB10_H

#include <memory>
#include <string>
#include "Tramite.h"

class TramiteFactory {
public:
    static std::shared_ptr<Tramite> crearTramite(const std::string& tipo,
                                                 const std::string& codigo,
                                                 const std::string& dni,
                                                 const std::string& nombre,
                                                 const std::string& estado = "Pendiente");
};

#endif // TRAMITE_FACTORY_LAB10_H
