#ifndef  _PLANNER_H
#define  _PLANNER_H

#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>
#include <memory>

#include "Fermata.h"
#include "Posizione.h"
#include "Orario.h"
#include "CriterioOttimizzazione.h"
#include "GrafoRete.h"
#include "ControllerRete.h"

class  Planner
{
private:
	std::shared_ptr<GrafoRete> grafo;
	bool flagGrafo;
	ControllerRete& rete;


private:
	

public:
	//chiamato da observer
	void invalidaGrafo();
	
	const GrafoRete& ricostruisciGrafo();

};
#endif
