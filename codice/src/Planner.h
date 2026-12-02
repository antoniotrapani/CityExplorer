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
	std::vector<std::unique_ptr<Tratta>> creaTratte(const Posizione & partenza,const Posizione & arrivo,const  Orario & orarioPartenza,const CriterioOttimizzazione&  criterio,const  int distanzaMaxPiedi);

	void invalidaGrafo();

};
#endif
