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
#include " Planner.h"

class RichiestaViaggio
{
private:
	Posizione partenza;

	Posizione arrivo;

	Orario orarioPartenza;

	CriterioOttimizzazione criterio;

	int distanzaMaxPiedi;

	Itinerario -itinerario;


public:
	RichiestaViaggio RichiestaViaggio(Posizione partenza, Posizione arrivo, Orario orarioPartenza, CriterioOttimizzazione criterio, int distanzaMaxPiedi);

	Itinerario pianificaItinerario( Planner planner);

};
#endif
