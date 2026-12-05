#ifndef CITY_EXPLORER_H
#define CITY_EXPLORER_H

#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "ControllerRete.h"
#include "Planner.h"
#include "Utente.h"
#include "Amministratore.h"
#include "Posizione.h"
#include "Orario.h"
#include "CriterioOttimizzazione.h"
#include "Itinerario.h"
#include "VisitatoreRete.h"
#include "PercorsoLinea.h"
#include "Btree.h"
#include "HashPassword.h"

enum class TipoUtente {
    ospite,
    registrato,
    amministratore
};

class CityExplorer
{
private:

	CityExplorer();
	/* costruttore privato per il singleton*/
	std::string nomeCittà;
	ControllerRete rete;
	Planner planner;
	Btree utenti; //dagli utenti registrati posso capire quali sono amministratori o no
	Utente* utenteCorrente;


	void sostituisciRete(ControllerRete nuovaRete);

	//questo mi serve per vedere se posso eseguire le operazioni amministratore
	void verificaAmministratore() const
	{
		if(!utenteCorrente || !(utenteCorrente->verificaAmministratore()))
			throw permessoNegato();
	}

public:



	//impedisco la copia e l'assegnazione perché è singleton
	CityExplorer(const CityExplorer &)= delete;	
	CityExplorer& operator=(const CityExplorer&)= delete;

	static CityExplorer& getInstance();
	void registrazione(std::string nome, std::string cognome, std::string email, std::string password);
	void accedi(std::string email, std::string password);



	
	void pianificaItinerario(const Posizione &partenza,const Posizione &arrivo,const Orario &orarioPartenza, const CriterioOttimizzazione &criterio,const int distanzaMaxPiedi);
	
	void esportaItinerario(Itinerario it);

	//chiama il move

	const std::string& creaFermata(std::string nome, Posizione posizione);

	void aggiungiFermataLinea(std::string codiceFermata, std::string codiceLinea, std::string direzione, int numeroFermataPrecedente, int intervalli);
	void creaCorsa(std::string codiceLinea, std::string direzione, std::string codiceCalendario, Array<Orario> orariFermate);
	void importaRete(std::string cartella);
	void visitaRete(VisitatoreRete v);
	void visitaLinea(std::string codiceLinea, VisitatoreRete v);
	void rimuoviFermataPercorso(std::string codiceLinea, std::string direzione, std::string codiceFermata);
	List<PercorsoLinea> eliminaFermata(std::string codiceFermata);
	void confermaEliminazioneFermata();
	void eliminaCorsa(std::string codiceLinea, std::string direzione, std::string codiceCorsa);
	void eliminaPercorsoLinea(std::string codiceLinea, std::string direzione);
	void eliminaLinea(std::string codiceLinea);

	//TODO: metti le funzioni di stampa menù controllando se l'utente è amministratore o regustrato o ospite

	TipoUtente getTipoUtente();
	void stampaMenuAmministratore();
	void stampaMenuUtente();
};
#endif
