#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "PercorsoLinea.h"
#include "Eccezioni.h"

PercorsoLinea::PercorsoLinea(std::string codicePercorso, std::vector<Fermata*>f)
{
    if(f.size() < 2)
    {
        throw PercorsoNonValido();
    }
    PercorsoLinea::codicePercorso = std::move(codicePercorso);
    PercorsoLinea::fermate = std::move(f);
}

//inserisco ordinato, l'ordine è secondo l'orario di arrivo alla prima fermata, ovvero Corsa::fermate[0].orario_arrivo;
void PercorsoLinea::creaCorsa(Calendario* calendario, std::vector<orariPassaggi> orariFermate)
{  
    //inserisco ordinato, l'ordine è secondo l'orario di arrivo alla prima fermata, ovvero Corsa::fermate[0].orario_arrivo;
    //crea
    //inserisciordinato
}

