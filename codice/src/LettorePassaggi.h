#ifndef LETTORE_PASSAGGI_H
#define LETTORE_PASSAGGI_H

#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include"ImportatoreGTFS.h"
#include "LettoreFileGTFS.h"
#include "Eccezioni.h"

class LettorePassaggi : public LettoreFileGTFS
{
	public:
		explicit LettorePassaggi(ImportatoreGTFS& imp) : importatore(imp) {}

	protected:

		void preparaColonne() override
		{
			iCorsa = colonna("trip_id");
			iFermata = colonna("stop_id");
			iSequenza = colonna("stop_sequence");
			iArrivo = colonna("arrival_time");
			iPartenza = colonna("departure_time");
		}

		void elaboraRiga(const std::vector<std::string>& c) override{
			
			const std::string codiceCorsa = campo(c, iCorsa);
			//se non ho il codice corsa lancio eccezione
			if(codiceCorsa.empty())
			{
				throw ErroreImportazione("Passaggio senza trip_id");
			}
			try
			{	
				const std::string& codiceFermata = campo(c, iFermata);
				if(codiceFermata.empty())
					 throw ErroreImportazione("Passaggio senza stop_id");
			
				const std::string& arr = campo(c, iArrivo);
        		const std::string& par = campo(c, iPartenza);
				//checko che non siano entrambi vuoti, se lo sono metto il passaggio non valido
				if(arr.empty() && par.empty())
				{
					throw OrariNonValidi("Questo passaggio non ha orario né di arrivo né di partenza");
				}
				//checko se uno dei due è vuoto, se lo è allora assumo che coincidano e fisso quello mancante a quello che c'è
				Orario arrivo(arr.empty() ? par : arr);
				Orario partenza(par.empty() ? arr : par);
				int sequenza = std::stoi(campo(c, iSequenza));
				importatore.passaggioLetto(codiceCorsa, sequenza, codiceFermata, arrivo, partenza);
			} catch(std::exception& e)
			{
				importatore.passaggioScartato(codiceCorsa);
				throw e;
			}
			
		}
	
	private:
		ImportatoreGTFS& importatore;
		std::size_t iCorsa, iFermata, iSequenza, iArrivo, iPartenza; //indici delle colonne nel file stops.txt
 
};
#endif
