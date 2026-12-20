#ifndef VISITATOREIMPORTRETE_H
#define VISITATOREIMPORTRETE_H

#include <cstddef>
#include <map>
#include <string>
#include <unordered_set>
#include <vector>

#include "VisitatoreRete.h"

class Fermata;
class Linea;

//Visitatore che controlla la coerenza della rete dopo un'importazione:
class VisitatoreImportRete : public VisitatoreRete
{
public:
    bool visita(const Fermata& fermata) override;
    bool visita(const Linea& linea) override;
    bool visita(const PercorsoLinea& percorso) override;
    bool visita(const Corsa& corsa) override;
    std::vector<std::string> risultato() const;

private:
    std::size_t numeroFermate = 0;                       
    std::unordered_set<const Fermata*> servite; //fermate che hanno almeno un percorso associato
    std::map<std::string, std::size_t> percorsiConCorse; //mappa che mi dice, dato un codice linea, quanti percorsi hanno almeno 1 corsa
    std::vector<std::string> avvisi;
    const Linea* lineaCorrente = nullptr;
};

#endif