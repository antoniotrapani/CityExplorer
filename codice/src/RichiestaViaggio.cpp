#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "RichiestaViaggio.h"

using namespace std;

RichiestaViaggio::RichiestaViaggio(Posizione partenza, Posizione arrivo, Orario orarioPartenza, CriterioOttimizzazione criterio, int distanzaMaxPiedi, Data data):
	partenza(partenza), arrivo(arrivo), orarioPartenza(orarioPartenza), criterio(criterio), distanzaMaxPiedi(distanzaMaxPiedi), dataViaggio(data)
{}

const Itinerario& RichiestaViaggio::pianificaItinerario( Planner& planner)
{
	try{
		std::vector<std::unique_ptr<Tratta>> tratte= planner.pianificaItinerario(*this);

	Orario orario1=tratte[0]->getOrarioInizio();//partenza
	Orario orario2=tratte[tratte.size() -1]->getOrarioFine();//arrivo
	int durata = orario2 - orario1;
	int numeroCambi=0;
	double distanzaAPiedi=0.0;
	std::string codiceCorsaCorrente="notavalidone";//lo inizio come invalido
	
	for(std::size_t i=0;i<tratte.size();i++){
		if(!(tratte[i]->verificaTrattaMezzo())){
			distanzaAPiedi+=tratte[i].get()->getDistanzaAPiedi();
			continue;
		}
		//qui ho la tratta mezzo
		if(tratte[i].get()->getCodiceCorsa()!=codiceCorsaCorrente){
			numeroCambi++;
			codiceCorsaCorrente = tratte[i].get()->getCodiceCorsa();
		}
		
	}

	itinerario = std::make_unique<Itinerario>(orario1, orario2, durata, numeroCambi, distanzaAPiedi, std::move(tratte));
	return getItinerario();
	}
	catch(std::exception& e)
	{
		throw e;
	}
}

