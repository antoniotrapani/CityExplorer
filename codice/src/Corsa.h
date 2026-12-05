#ifndef CORSA_H
#define CORSA_H

#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "Calendario.h"
#include "Array.h"
#include "Passaggio.h"
#include "Intervalli.h"
#include "Orario.h"
#include "Fermata.h"
#include "VisitatoreRete.h"

class Corsa
{
private:
	std::string codice;
	Calendario* calendario;
	std::vector <Passaggio> passaggi;


private:
	void shiftaOrari(int posizione, Intervalli intervalli);
	std::string creaCodicePassaggio()
	{
		std::string prefisso;
		for(unsigned char c: codice)
		{
			if(isalpha(c))
			{
				prefisso += c;
				if(prefisso.size() == 2)
					break;
			}
		}

		if(prefisso.size() < 2)
			prefisso += 'X';
		
		std::string codicePassaggio;
		codicePassaggio = prefisso + std::to_string(passaggi.size());
		return codicePassaggio;
	}

public:
	//sto passando i vettori per riferimento, sono sola lettura per le corse, non unique ptr ovviamente perché non li possiede

	Corsa(Calendario* calendario, std::vector<orariPassaggi>& orariFermate, std::vector<Fermata*>& fermate);
	void aggiungiFermata(Fermata f, int numeroFermataPrecedente, Intervalli intervalli);
	void rimuoviFermata(std::string codiceFermata);
	void accetta(VisitatoreRete v);
	const Orario& orarioPartenza();

};
#endif
