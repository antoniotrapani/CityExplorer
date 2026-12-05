#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "Corsa.h"

//pre condizione: le fermate seguono il percoso linea, quindi gli orari seguono ordine 
//cronologico, cioè fermata[0].orarioPartenza < fermata[1].orarioPartenza, quindi se creo
//e inserisco di fila sicuramente sto inserendo ordinato per orarioPartenza
Corsa::Corsa(Calendario* calendario, std::vector<orariPassaggi>& orariFermate, std::vector<Fermata*>& fermate)	
{
    Corsa::calendario = calendario;
    for(std::size_t i = 0; i<fermate.size(); i++)
    {
        std::string codice = creaCodicePassaggio();
        passaggi.emplace_back(std::move(codice), fermate[i], orariFermate[i].aOrario, orariFermate[i].pOrario);
    }
}

void Corsa::aggiungiFermata(Fermata f, int numeroFermataPrecedente, Intervalli intervalli)
{
}

void Corsa::shiftaOrari(int posizione, Intervalli intervalli)
{
}

void Corsa::rimuoviFermata(std::string codiceFermata)
{
}

void Corsa::accetta(VisitatoreRete v)
{
}
