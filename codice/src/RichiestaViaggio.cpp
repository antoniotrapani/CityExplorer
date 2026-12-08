#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "RichiestaViaggio.h"

using namespace std;

RichiestaViaggio::RichiestaViaggio(const Posizione& partenza,const Posizione& arrivo,const Orario & orarioPartenza,const  CriterioOttimizzazione & criterio,const  int distanzaMaxPiedi)
{

}

Itinerario& RichiestaViaggio::pianificaItinerario( Planner planner)
{
	std::vector<std::unique_ptr<Tratta>> tratte= planner.pianificaItinerario(*this);

	Orario orario1=tratte[0].get()->getOrarioInizio();//partenza
	Orario orario2=tratte[tratte.size()].get()->getOrarioFine();//arrivo
	int durata = orario2.getMinuti()-orario1.getMinuti();
	int numeroCambi=0;
	int distanzaAPiedi=0;
	std::string codiceCorsaCorrente="dfghj";//lo inizio come invalido
	
	for(std::size_t i=0;i<tratte.size();i++){
		if(!(tratte[i].get()->verificaTrattaMezzo())){
			distanzaAPiedi+=tratte[i].get()->getDistanzaAPiedi();
			continue;
		}
		//qui ho la tratta mezzo
		if(tratte[i].get()->getCodiceCorsa()!=codiceCorsaCorrente){
			numeroCambi++;
		}
		
	}

	std::make_unique<Itinerario>();
	
}
