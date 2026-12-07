#ifndef VISITATOREGRAFO_H
#define VISITATOREGRAFO_H

#include <cstddef>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

#include "VisitatoreRete.h"
#include "GrafoRete.h"     

#include "Linea.h"
#include "PercorsoLinea.h"

class VisitatoreGrafo: public VisitatoreRete
{
    public: 
        VisitatoreGrafo() = default;

        bool visita(const Fermata& f) override;
        bool visita(const Linea& l) override;
        bool visita(const Corsa& c) override;
        bool visita(const PercorsoLinea& p) override;

        std::shared_ptr<const GrafoRete> risultatoCreazione(double distanzaMaxPiedi);
    
    private:
        std::unordered_map<std::string, std::size_t> indiciFermate;
        std::vector<infoFermata> fermate;
        std::vector<infoCorsa> corse;
        std::vector<ConnessioneMezzo> conMezzi;

        const Linea* lineaCorrente = nullptr;
        const PercorsoLinea* percorsoCorrente = nullptr;
};

#endif