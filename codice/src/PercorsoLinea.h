#ifndef PERCORSO_LINEA_H
#define PERCORSO_LINEA_H

#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>
#include<memory>
#include "Array.h"
#include "Fermata.h"
#include "Corsa.h"
#include "Intervalli.h"
#include "Calendario.h"
#include "Orario.h"
#include "VisitatoreRete.h"

class PercorsoLinea
{
private:
	std::string codicePercorso;
	std::vector<Fermata*> fermate;
	std::vector<std::unique_ptr<Corsa>> corse;
	void inserisciCorsaOrdinato(std::unique_ptr<Corsa> C)
	{
		//inserimento ordinato
		if(corse.empty() || corse[0]->orarioPartenza() >= C->orarioPartenza() || corse[0]->orarioPartenza() >= C->orarioPartenza())
		{
			corse.insert(corse.begin(), std::move(C));
			return;
		}
		else if (corse[corse.size() -1]->orarioPartenza() <= C->orarioPartenza())
		{
			corse.push_back(std::move(C));
			return;
		}
		for(std::size_t i = 1; i<corse.size(); i++)
		{	
			if(i == corse.size())
			{
				corse.push_back(std::move(C));
				break;
			}
			if((corse[i-1]->orarioPartenza() <= C->orarioPartenza()) && (corse[i]->orarioPartenza() >= C->orarioPartenza()))
				{	
					corse.insert(corse.begin() + i, std::move(C));
					return;
				}
		}
	}


public:
	PercorsoLinea(std::string codicePercorso, std::vector<Fermata*> fermate);
	void getFermate();
	void inserisciFermata(Fermata f, int numeroFermataPrecedente, Intervalli intervalli);
	void creaCorsa(Calendario* calendario, std::vector<orariPassaggi> orariFermate);
	void rimuoviFermata(std::string codiceFermata);
	void eliminaCorsa(std::string codiceCorsa);
	void eliminaCorse();
	void checkUsoFermata(std::string codiceFermata);
	void accetta(VisitatoreRete v);

};
#endif
