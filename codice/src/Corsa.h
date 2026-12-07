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
	int numeroPassaggi;

private:
	void shiftaOrari(int posizione, orariPassaggi intervalli);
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

		while(prefisso.size() < 2)
			prefisso += 'X';
		
		std::string codicePassaggio;
		codicePassaggio = prefisso + std::to_string(numeroPassaggi);
		return codicePassaggio;
	}

public:
	//sto passando i vettori per riferimento, sono sola lettura per le corse, non unique ptr ovviamente perché non li possiede

	Corsa(std::string codice, Calendario* calendario, std::vector<orariPassaggi>& orariFermate, std::vector<Fermata*>& fermate);
	void accetta(VisitatoreRete v);
	const Orario& orarioPartenza() const;
	const std::string& getCodice() const;

	//se inserisco in testa passo 0 come numFermataPrecedente
	const std::string& aggiungiFermata(Fermata* F, const orariPassaggi& intervalli, const int& numFermataPrecedente);


};
#endif
