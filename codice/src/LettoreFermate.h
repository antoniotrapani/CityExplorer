#ifndef LETTORE_FERMATE_H
#define LETTORE_FERMATE_H

#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "LettoreCSV.h"
#include "LettoreFileGTFS.h"
#include "importatoreGTFS.h"
#include "Posizione.h"
class LettoreFermate : LettoreFileGTFS
{
	private:

	ImportatoreGTFS& importatore;
	std::size_t indiceCodice;
	std::size_t indiceNome;	
	std::size_t indiceLatitudine;
	std::size_t indiceLongitudine;
	std::size_t indiceTipo;

	public:
		explicit LettoreFermate(ImportatoreGTFS & i): importatore(i){}


	protected:

	void preparaColonne()override{
		indiceCodice=colonna("stop_id");
		indiceNome=colonna("stop_name");
		indiceLatitudine=colonna("stop_lat");
		indiceLongitudine=colonna("stop_lon");
		indiceTipo=colonnaFacoltativa("location_type");
	}

	void elaboraRiga(const std::vector<std::string>& riga)override{
		const std::string& tipo=campo(riga,indiceTipo);

		//ci sono diversi tipi di fermtata
		//0 oppure vuoto per una fermata
		//1 per una stazione
		//2 per un ingresso ad una stazione o metro
		//3 un nodo
		//4 l'area di imbarco 
		// se non è una fermata non ci interessa e quindi salto la riga
		if(!tipo.empty()&&tipo!="0"){
			return;
		}

		Posizione pos(std::stod(campo(riga,indiceLatitudine)),std::stod(campo(riga,indiceLongitudine)));
		importatore.fermataLetta(campo(riga,indiceCodice),campo(riga,indiceNome),pos);
	}
	

};
#endif
