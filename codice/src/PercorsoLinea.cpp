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
const std::string& PercorsoLinea::creaCorsa(const Calendario* calendario, const std::vector<orariPassaggi>& orariFermate)
{  
    //inserisco ordinato, l'ordine è secondo l'orario di arrivo alla prima fermata, ovvero Corsa::fermate[0].orario_arrivo;
    //crea
    //inserisciordinato
    auto C = std::make_unique<Corsa>(calendario, orariFermate, fermate);
    inserisciCorsaOrdinato(std::move(C));
    return C->getCodice();
}

const std::string& PercorsoLinea::getNomeFermataInizio() const
{
    return fermate[0]->getNome();
}

const std::string& PercorsoLinea::getNomeFermataFine() const
{
    return fermate[fermate.size()-1]->getNome();
}

const std::string& PercorsoLinea::getCodice() const{
    return codicePercorso;
}

const std::size_t& PercorsoLinea::getNumeroFermate() const
{
    return fermate.size();
}
