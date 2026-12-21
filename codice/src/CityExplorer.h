#ifndef CITY_EXPLORER_H
#define CITY_EXPLORER_H

#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>
#include <map>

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
#include "ImportatoreGTFS.h"
#include "Luogo.h"
#include "ArchivioSistema.h"
#include "UtenteOspite.h"
#include"EsportatoreGJson.h"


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
	ControllerRete rete;
	Planner planner;
	Btree<std::string ,UtenteRegistrato> utenti; //dagli utenti registrati posso capire quali sono amministratori o no
	UtenteOspite ospite;
	Utente* utenteCorrente;
	Btree<std::string,Luogo>luoghi;
	bool inizializzato=false;


	//questo mi serve per vedere se posso eseguire le operazioni amministratore
	void verificaAmministratore() const
	{
		if(!utenteCorrente || !(utenteCorrente->verificaAmministratore()))
			throw PermessoNegato();
	}

	
	void inserisciLuogo();
	void inserisciUtenteInizio();

public:

	void inizializza(const std::string& nomeCartella);
	static CityExplorer& CityExplorer::getInstance();
	//impedisco la copia e l'assegnazione perché è singleton
	CityExplorer(const CityExplorer &)= delete;	
	CityExplorer& operator=(const CityExplorer&)= delete;
	Fermata* cercaFermata(const std::string& codice); 
	static CityExplorer& getInstance();
	void registrazione(std::string nome, std::string cognome, std::string email, std::string password);
	void accedi(std::string email, std::string password);

	
	const Itinerario& pianificaItinerario(const Posizione &partenza,const Posizione &arrivo,const Orario &orarioPartenza, const CriterioOttimizzazione &criterio,const int distanzaMaxPiedi, const Data& d);
	

	//chiama il move
	bool validaAmministratore();
	const std::string& creaFermata(std::string nome, Posizione posizione);
	const std::string& creaCorsa(const std::string& codiceLinea, const std::string& codicePercorso, const std::string& codiceCalendario, const std::vector<orariPassaggi>& orariFermate);
	//TODO: metti le funzioni di stampa menù controllando se l'utente è amministratore o regustrato o ospite
	TipoUtente getTipoUtente();
	const std::size_t& getNumeroFermateLinea(const std::string& codLinea, const std::string& codPercorso) const ;

	void aggiungiFermataAPercorso(const std::string& codLinea,const std::string& codPercorso,const std::string& codFermata, int& numeroFermataPrecedente,int tPrec, int tSucc);
	Posizione cercaLuogo(std::string& nomeLuogo)
	{
		try{
			return rete.cercaLuogo(nomeLuogo);
		} catch(std::exception& e)
		{
			throw e;
		}
	}
	const std::vector<const Fermata*> cercaFermataNome(const std::string& nomeFermata)
	{
		try{
			return rete.cercaFermataNome(nomeFermata);
		} catch(std::exception& e)
		{
			throw e;
		}
	}

	infoImportazione importaReteSistema(const std::string& nomeCartella);

	void esportaItinerario(const Itinerario& it,const std::string& nomeFileDestinazione);

};
#endif
