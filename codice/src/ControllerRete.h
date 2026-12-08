#ifndef CONTROLLER_RETE_H
#define CONTROLLER_RETE_H

#include <string>
#include<algorithm>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>
#include <unordered_map>
#include<map>
#include<memory>


#include "Fermata.h"
#include "RBTree.h"
#include "Linea.h"
#include "Calendario.h"
#include "Luogo.h"
#include "PercorsoLinea.h"
#include "Posizione.h"
#include "Orario.h"
#include "VisitatoreRete.h"
#include "VisitatoreGrafo.h"
#include "OsservatoreGrafo.h"

class ControllerRete
{
private:
	std::unordered_map<std::string, std::unique_ptr<Fermata>> fermate;
	std::unordered_map<std::string, std::unique_ptr<Calendario>> calendari;
	std::map<std::string, std::unique_ptr<Linea>> linee;
	int contatoreFermate;
	std::vector<OsservatoreRete*> osservatori;

	std::string creaCodiceFermata(const std::string& nome){
		std::string prefisso;
		for(unsigned char c: nome){
			if(std::isalpha(c)){
				prefisso += static_cast<char>(std::toupper(c));
				if (prefisso.size()==2)
					break;
			}
		}
		if(prefisso.size()<2){
			prefisso+='X';
		}
		std::string codice;

		//per evitare che ci siano duplicati

		do{
			codice=prefisso + std::to_string(++contatoreFermate);
		}while(fermate.find(codice)!= fermate.end());
		
		return codice;
	}
	void notifica()
	{	//faccio sapere agli iscritti che la rete è stata modificata
		for (OsservatoreRete* o : osservatori)
        o->reteModificata();
	}

public:

	Fermata* cercaFermata(const std::string& codice);
	//crea e aggiunge la fermata, lancia eccezione 
	const std::string& creaFermata(const std::string& nome,const Posizione& posizione);
	const std::string& creaCorsa(const std::string& codiceLinea, const std::string& codicePercorso, const std::string& codiceCalendario, const std::vector<orariPassaggi>&orariFermate);

	const std::size_t& getNumeroFermate(const std::string& codLinea, const std::string& codPercorso) const;

	void inserisciFermataAPercorso(const std::string& codLinea, const std::string& codPercorso, const std::string& codFermata,int& numeroFermataPrecedente, int tPrec,int tSucc);

	std::shared_ptr<const GrafoRete> costruisciGrafo()const;

	void aggiungiOsservatore(OsservatoreRete* o);
	void rimuoviOsservatore(OsservatoreRete* o);
};
#endif
