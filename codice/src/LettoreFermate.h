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
	}

	

};
#endif
