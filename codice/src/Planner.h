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

class  Planner : public OsservatoreRete
{
private:
	std::shared_ptr<const GrafoRete> grafo;
	bool flagGrafo = false;
	ControllerRete& rete;
	//metodo che aggiorna
	const GrafoRete& ricostruisciGrafo(){
		
	if(!flagGrafo)
	{
		rete.costruisciGrafo();
		flagGrafo = true;
	}
	return *grafo;
	}
	
public:
	Planner(ControllerRete& rete);
	//chiamato da observer
	void invalidaGrafo();
	void reteModificata() override;

};
#endif
