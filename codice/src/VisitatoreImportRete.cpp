#include "VisitatoreImportRete.h"

#include "Fermata.h"
#include "Linea.h"
#include "PercorsoLinea.h"

bool VisitatoreCoerenza::visita(const Fermata&)
{
    numeroFermate++;
    return true;
}

bool VisitatoreCoerenza::visita(const Linea& linea)
{
    lineaCorrente = &linea;
    percorsiConCorse[linea.getCodice()] = 0;   
    return true;                              
}

bool VisitatoreCoerenza::visita(const PercorsoLinea& percorso)
{
    if (percorso.getNumeroCorse() == 0)
    {
        avvisi.push_back("Percorso " + percorso.getCodice() + " senza corse");
    }
    else
    {
        percorsiConCorse[lineaCorrente->getCodice()]++;
        for (const Fermata* f : percorso.getFermate())
            servite.insert(f);
    }
    return false;
}

bool VisitatoreCoerenza::visita(const Corsa&)
{
    return false; 
}

std::vector<std::string> VisitatoreCoerenza::risultato() const
{
    std::vector<std::string> esito = avvisi;

    for (const auto& [codice, quanti] : percorsiConCorse)
        if (quanti == 0)
            esito.push_back("Linea " + codice + " senza corse valide");

    std::size_t nonServite = numeroFermate - servite.size();
    if (nonServite > 0)
        esito.push_back(std::to_string(nonServite) + " fermate non servite da nessuna corsa");

    return esito;
}