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


using namespace std;

class RichiestaViaggio
{
private:
	Posizione partenza;

	Posizione arrivo;

	Orario orarioPartenza;

	CriterioOttimizzazione criterio;

	int distanzaMaxPiedi;

	unique_ptr<Itinerario> itinerario;


public:
	RichiestaViaggio(const Posizione& partenza,const Posizione& arrivo,const Orario & orarioPartenza,const  CriterioOttimizzazione & criterio,const  int distanzaMaxPiedi);

	Itinerario& pianificaItinerario( Planner planner);

};
#endif
