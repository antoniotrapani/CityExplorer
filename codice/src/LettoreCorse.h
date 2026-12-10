#ifndef LETTORE_CORSE_H
#define LETTORE_CORSE_H

#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "LettoreCSV.h"
#include "LettoreFileGTFS.h"
#include"ImportatoreGTFS.h"

class LettoreCorse: public LettoreFileGTFS
{
	private:
		ImportatoreGTFS& importatore;
		std::size_t indiceCorsa;
		std::size_t indiceLinea;
		std::size_t indiceCalendario;
		std::size_t indiceDestinazione;
		std::size_t indiceDirezione;
	public:

		explicit LettoreCorse(ImportatoreGTFS& i): importatore(i){}

	protected:
	
		void preparaColonne()override{
			indiceCorsa= colonna("trip_id");
			indiceLinea = colonna("route_id");
			indiceCalendario= colonna("service_id");
			indiceDestinazione= colonnaFacoltativa("trip_headsign");
			indiceDirezione= colonnaFacoltativa("direction_id");
		}

		void elaboraRiga(const std::vector<std::string>&riga)override{

			//per la direzione mostro o la direzione del file oppure la destinazione
			std::string direzione=campo(riga,indiceDestinazione);

			if(direzione.empty()){
				direzione= campo(riga,indiceDestinazione);
			}

			//se è vuota anche la direzione l'importatore usa il nome dell'ultima fermata

			importatore.corsaLetta(campo(riga,indiceCorsa),campo(riga,indiceLinea),campo(riga,indiceCalendario),direzione);

		}

};
#endif
