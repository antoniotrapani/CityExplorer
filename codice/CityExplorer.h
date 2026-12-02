#ifndef CITY_EXPLORER_H
#define CITY_EXPLORER_H

#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "String.h"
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
	String nomeCittà;

	ControllerRete rete;

	 Planner planner;

	B-tree<String,Utente> utenti;

	B-tree<String,Amministratore> amministratori;

	Utente utenteCorrente;


private:
	void sostituisciRete(ControllerRete nuovaRete);

public:
	void registrazione(String nome, String cognome, String email, String password);

	void accedi(String email, String password);

	void pianificaItinerario(Posizione partenza, Posizione arrivo, Orario orarioPartenza, CriterioOttimizzazione criterio, int distanzaMaxPiedi);

	void esportaItinerario(Itinerario it);

	void creaFermata(String nome, Posizione posizione);

	void aggiungiFermataLinea(String codiceFermata, String codiceLinea, String direzione, int numeroFermataPrecedente, int intervalli);

	void creaCorsa(String codiceLinea, String direzione, String codiceCalendario, Array<Orario> orariFermate);

	void importaRete(String cartella);

	void visitaRete(VisitatoreRete v);

	void visitaLinea(String codiceLinea, VisitatoreRete v);

	void rimuoviFermataPercorso(String codiceLinea, String direzione, String codiceFermata);

	List<PercorsoLinea> eliminaFermata(String codiceFermata);

	void confermaEliminazioneFermata();

	void eliminaCorsa(String codiceLinea, String direzione, String codiceCorsa);

	void eliminaPercorsoLinea(String codiceLinea, String direzione);

	void eliminaLinea(String codiceLinea);

};
#endif
