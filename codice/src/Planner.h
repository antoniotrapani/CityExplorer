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
#include"Itinerario.h"
#include"RichiestaViaggio.h"
#include"Csa.h"
#include"TrattaAPiedi.h"
#include"TrattaMezzo.h"

class  Planner : public OsservatoreRete
{
private:
	std::shared_ptr<const GrafoRete> grafo;
	bool flagGrafo = false;
	ControllerRete rete;
	//metodo che aggiorna
	const GrafoRete& ricostruisciGrafo(){
		
	if(!flagGrafo)
	{
		grafo= rete.costruisciGrafo();
		flagGrafo = true;
	}
	return *grafo;
	}
	
	std::vector<std::unique_ptr<Tratta>> creaTratteItinerario(const std::vector<PassoItinerario>& passi,Posizione inizioRichiesta,Posizione fineRichiesta) const {
		std::vector<std::unique_ptr<Tratta>> tratte;
		for(auto& p:passi){
			if(p.tipo==PassoItinerario::Tipo::PIEDI){
				Posizione p1;
				Posizione p2;

				//non sono sono andato da nessuna parte
				if(p.fermataA==CSA::NESSUNA){
					p2=fineRichiesta;
				}
				else {
					p2= grafo->getFermata(p.fermataA).pos;
				}
				if(p.fermataDa==CSA::NESSUNA){
					p1=inizioRichiesta;
				}
				else{
					p1= grafo->getFermata(p.fermataDa).pos;
				}

				tratte.push_back(std::make_unique<TrattaAPiedi>(p.partenza,p.arrivo,p1,p2,p.metri));
			}
			else if(p.tipo==PassoItinerario::Tipo::MEZZO){
				const infoCorsa& c= grafo->getCorsa(p.corsa);
				tratte.push_back(std::make_unique<TrattaMezzo>(p.partenza,p.arrivo,c,grafo->getFermata(p.fermataDa),grafo->getFermata(p.fermataA)));
			}
		}
		return tratte;
	}
public:
	Planner(ControllerRete& rete);
	//chiamato da observer
	void reteModificata() override;
	std::vector<std::unique_ptr<Tratta>> pianificaItinerario(const RichiestaViaggio & R);

};

#endif
