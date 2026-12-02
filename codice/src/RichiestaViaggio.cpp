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
	/*vector<unique_ptr<Tratta>>*/ auto tratte =planner.creaTratte(partenza,arrivo,orarioPartenza,criterio,distanzaMaxPiedi);

	//crea un nuovo itinerario a partire dalle tratte
	// non posso copiare le tratte dato che sono unique pointer quindi uso move
	itinerario = make_unique<Itinerario>(move(tratte));

	return *itinerario;
}
