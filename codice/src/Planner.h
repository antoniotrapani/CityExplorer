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

class  Planner : public Osservatore
{
private:
	std::shared_ptr<const GrafoRete> grafo;
	bool flagGrafo;
	ControllerRete& rete;


private:
	

public:
	Planner(std::shared_ptr<const GrafoRete> grafo,ControllerRete& rete);

	//chiamato da observer
	void invalidaGrafo();
	
	const GrafoRete& ricostruisciGrafo();

};
#endif
