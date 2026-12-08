#ifndef CORSA_H
#define CORSA_H

#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "Calendario.h"
#include "Passaggio.h"
#include "Orario.h"
#include "Fermata.h"
#include "VisitatoreRete.h"

struct infoCorsa{
	std::string codiceCorsa;
	std::string codiceLinea;
	std::string direzione;
	TipoMezzo tipoMezzo;
	Calendario Calendario;
};
class Corsa
{
private:
	std::string codice;
	Calendario* calendario;
	std::vector <Passaggio> passaggi;
	int numeroPassaggi;

private:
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
		numeroPassaggi++;
		codicePassaggio = prefisso + std::to_string(numeroPassaggi);
		return codicePassaggio;
	}

public:
	//sto passando i vettori per riferimento, sono sola lettura per le corse, non unique ptr ovviamente perché non li possiede

	Corsa(std::string codice, Calendario* calendario, std::vector<orariPassaggi>& orariFermate, std::vector<Fermata*>& fermate);
	void accetta(VisitatoreRete& v) const;
	const Orario& orarioPartenza() const;
	const std::string& getCodice() const;
	const std::vector<Passaggio>& getPassaggi() const;
	//se inserisco in testa passo 0 come numFermataPrecedente
	void aggiungiFermata(Fermata* f, std::size_t numFermataPrecedente, int tPrec, int tSucc);
	Calendario* getCalendario() const {return calendario;};

};
#endif
