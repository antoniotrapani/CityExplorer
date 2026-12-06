#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "Linea.h"
#include "Eccezioni.h"


const std::string& Linea::creaCorsa(const std::string& codicePercorso, const Calendario* calendario, const std::vector<orariPassaggi>& orariFermate)
{
    for(std::size_t i = 0; i<percorsi.size(); i++)
    {
        if(percorsi[i]->getCodice() == codicePercorso)
            return  percorsi[i]->creaCorsa(calendario, std::move(orariFermate));
    }
    throw NonEsiste("Il percorso con codice: "+codicePercorso);
}

const std::size_t& Linea::getNumeroFermate(const std::string& codicePercorso) const{
    for(std::size_t i = 0; i<percorsi.size(); i++)
    {
        if(percorsi[i]->getCodice() == codicePercorso)
            return  percorsi[i]->getNumeroFermate();
    }
    throw NonEsiste("Il percorso con codice: "+codicePercorso);
}
