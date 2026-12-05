#ifndef CONTROLLER_RETE_H
#define CONTROLLER_RETE_H

#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>
#include <unordered_map>
#include<memory>

#include "Fermata.h"
#include "RBTree.h"
#include "Linea.h"
#include "Calendario.h"
#include "Luogo.h"
#include "List.h"
#include "PercorsoLinea.h"
#include "Posizione.h"
#include "Array.h"
#include "Orario.h"
#include "VisitatoreRete.h"

class ControllerRete
{
private:
	std::unordered_map<std::string, std::unique_ptr<Fermata>> fermate;
	RBTree<std::string,Linea> linee;
	std::unordered_set<std::string,Calendario> calendari;
	RBTree<std::string,Luogo> luoghi;

	std::string codiceFermataInEliminazione;

	List<PercorsoLinea> usiInEliminazione;

	int contatoreFermate;

	std::string creaCodice(const std::string& nome){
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

public:

	Fermata* cercaFermata(const std::string& codice);

	//crea e aggiunge la fermata, lancia eccezione 
	const std::string& creaFermata(const std::string& nome,const Posizione& posizione);

	void aggiungiLinea(Linea l);

	void aggiungiCalendario(Calendario c);

	void aggiungiFermataLinea(std::string codiceFermata, std::string codiceLinea, std::string direzione, int numeroFermataPrecedente, int Intervalli);

	void creaCorsa(std::string codiceLinea, std::string direzione, std::string codiceCalendario, Array<Orario> orariFermate);

	void cercaLinea(std::string codiceLinea);

	void accetta(VisitatoreRete v);

	void rimuoviFermataPercorso(std::string codiceLinea, std::string direzione, std::string codiceFermata);

	void eliminaFermata(std::string codiceFermata);

	void confermaEliminazioneFermata();

	void eliminaCorsa(std::string codiceLinea, std::string direzione, std::string codiceCorsa);

	void eliminaPercorsoLinea(std::string codiceLinea, std::string direzione);

	void eliminaLinea(std::string codiceLinea);

	void validaRete();

};
#endif
