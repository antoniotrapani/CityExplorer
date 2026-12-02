#ifndef  _PLANNER_H
#define  _PLANNER_H

#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "GrafoRete.h"
#include "List.h"
#include "Fermata.h"
#include "Stack.h"
#include "Tratta.h"
#include "Posizione.h"
#include "Orario.h"
#include "CriterioOttimizzazione.h"

class  Planner
{
private:
	GrafoRete grafo;


private:
	void scansionaConnessioni(List<Fermata> origini, List<Fermata> destinazioni);

	Stack<Tratta> ricostruisciPercorso();

public:
	Stack<Tratta> creaTratte(Posizione partenza, Posizione arrivo, Orario orarioPartenza, CriterioOttimizzazione criterio, int distanzaMaxPiedi);

	void invalidaGrafo();

};
#endif
