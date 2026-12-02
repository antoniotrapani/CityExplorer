#ifndef CITY_EXPLORER_H
#define CITY_EXPLORER_H

#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "ControllerRete.h"
#include " Planner.h"
#include "B-tree.h"
#include "Utente.h"
#include "Amministratore.h"
#include "Posizione.h"
#include "Orario.h"
#include "CriterioOttimizzazione.h"
#include "Itinerario.h"
#include "Array.h"
#include "VisitatoreRete.h"
#include "List.h"
#include "PercorsoLinea.h"

class CityExplorer
{
private:
	std::string nomeCittà;

	ControllerRete rete;

	 Planner planner;

	B-tree<std::string,Utente> utenti;

	B-tree<std::string,Amministratore> amministratori;

	Utente utenteCorrente;


private:
	void sostituisciRete(ControllerRete nuovaRete);

public:
	void registrazione(std::string nome, std::string cognome, std::string email, std::string password);

	void accedi(std::string email, std::string password);

	void pianificaItinerario(Posizione partenza, Posizione arrivo, Orario orarioPartenza, CriterioOttimizzazione criterio, int distanzaMaxPiedi);

	void esportaItinerario(Itinerario it);

	void creaFermata(std::string nome, Posizione posizione);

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

};
#endif
