#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "Corsa.h"

//pre condizione: le fermate seguono il percoso linea, quindi gli orari seguono ordine 
//cronologico, cioè fermata[0].orarioPartenza < fermata[1].orarioPartenza, quindi se creo
//e inserisco di fila sicuramente sto inserendo ordinato per orarioPartenza
Corsa::Corsa(std::string codice, Calendario* calendario, std::vector<orariPassaggi>& orariFermate, std::vector<Fermata*>& fermate)	
{
    Corsa::calendario = calendario;
    for(std::size_t i = 0; i<fermate.size(); i++)
    {
        std::string cod = creaCodicePassaggio();
        passaggi.emplace_back(std::move(cod), fermate[i], orariFermate[i].aOrario, orariFermate[i].pOrario);
        numeroPassaggi++;
    }
    Corsa::codice = std::move(codice);
}

const Orario& Corsa::orarioPartenza() const
{
    return passaggi[0].getOrarioArrivo();
}

const std::string& Corsa::getCodice() const
{
    return codice;
}

const std::string& Corsa::aggiungiFermata(Fermata* F, orariPassaggi& intervalli) {

}