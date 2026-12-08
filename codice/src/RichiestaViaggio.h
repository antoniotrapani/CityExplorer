#ifndef RICHIESTA_VIAGGIO_H
#define RICHIESTA_VIAGGIO_H

#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "Posizione.h"
#include "Orario.h"
#include "CriterioOttimizzazione.h"
#include "Itinerario.h"
#include "Planner.h"
#include "Data.h"




class RichiestaViaggio
{
private:
	Posizione& partenza;

	Posizione& arrivo;

	Orario& orarioPartenza;

	CriterioOttimizzazione& criterio;

	int& distanzaMaxPiedi;

	std::unique_ptr<Itinerario> itinerario;

	Data& dataViaggio;


public:
	RichiestaViaggio(const Posizione& partenza,const Posizione& arrivo,const Orario & orarioPartenza,const  CriterioOttimizzazione & criterio,const  int distanzaMaxPiedi);

	Itinerario& pianificaItinerario( Planner planner);

	const Posizione& getPartenza() const { return partenza; }
	const Posizione& getArrivo() const { return arrivo; }
	const Orario& getOrarioPartenza() const { return orarioPartenza; }
	CriterioOttimizzazione getCriterio() const { return criterio; }
	int getDistanzaMaxPiedi() const { return distanzaMaxPiedi; }
	const Itinerario* getItinerario() const { return itinerario.get(); }
	const Data& getDataViaggio() const { return dataViaggio; }

	
};
#endif
