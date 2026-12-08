#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "Planner.h"

Planner::Planner(ControllerRete& rete)
{	
	Planner::rete = rete;
    rete.aggiungiOsservatore(this);    //iscrizione agli osservatori
}

Planner::~Planner()
{
    rete.rimuoviOsservatore(this);     
}

void Planner::reteModificata()
{
    flagGrafo = false;              
}

std::vector<std::unique_ptr<Tratta>>  Planner::pianificaItinerario(const RichiestaViaggio & R){
    //se il grafo è invalidato lo ricostruisco
    CSA algoritmo = CSA(ricostruisciGrafo());//lui cotrolla già se era invalido e lo ricarico

    Posizione partenza= R.getPartenza();
    Posizione arrivo= R.getArrivo();
    Orario orarioPartenza= R.getOrarioPartenza();
    int distanzaMaxPiedi= R.getDistanzaMaxPiedi();
    Data dataViaggio= R.getDataViaggio();

    std::vector<PassoItinerario> risultato= algoritmo.cerca(partenza,arrivo,orarioPartenza,distanzaMaxPiedi,dataViaggio);
    if(risultato.empty()){
        throw NessunPercorsoTrovato();
    }

    //converto ogni passoItinerario in una tratta
    return std::move(creaTratteItinerario(risultato,R.getPartenza(),R.getArrivo()));

}
