#ifndef PERCORSO_LINEA_H
#define PERCORSO_LINEA_H

#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>
#include<memory>
#include "Fermata.h"
#include "Corsa.h"
#include "Calendario.h"
#include "Orario.h"
#include "VisitatoreRete.h"
#include "ControllerRete.h"
class PercorsoLinea
{
	friend ControllerRete;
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
	std::string creaCodiceCorsa()
	{
		std::string prefisso;
		for(unsigned char c: codicePercorso)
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
		
		std::string codiceCorsa;
		codiceCorsa = prefisso + std::to_string(corse.size());
		return std::move(codiceCorsa);
	}

	void creaCorsaGTFS(const std::string& codice, const Calendario* calendario, const std::vector<orariPassaggi>& orariFermate)
	{
		if(cercaCorsa(codice))
			throw ElementoGiaPresente("La corsa di codice", codice);
		std::unique_ptr<Corsa> C = std::make_unique<Corsa>(codice, calendario, std::move(orariFermate));
		inserisciCorsaOrdinato(std::move(C));
	}


public:
	PercorsoLinea(std::string codicePercorso, std::vector<Fermata*> fermate);
	const std::vector<Fermata*>& getFermate()const;
	void inserisciFermata(Fermata* f, std::size_t numeroFermataPrecedente, int tPrec, int tSucc);
	const std::string& creaCorsa(const Calendario* calendario, const std::vector<orariPassaggi>& orariFermate);
	const std::string& getNomeFermataInizio() const;
	const std::string& getNomeFermataFine() const;
	const std::string& getCodice() const;
	const std::size_t getNumeroFermate() const;
	void accetta(VisitatoreRete& v) const;
	bool cercaCorsa(const std::string& codiceCorsa) const;
	const std::size_t getNumeroCorse() const
	{
		return corse.size();
	}
	
};
#endif
