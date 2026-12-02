#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "CityExplorer.h"


void CityExplorer::registrazione(String nome, String cognome, String email, String password)
{
}

void CityExplorer::accedi(String email, String password)
{
}

void CityExplorer::pianificaItinerario(Posizione partenza, Posizione arrivo, Orario orarioPartenza, CriterioOttimizzazione criterio, int distanzaMaxPiedi)
{
}

void CityExplorer::esportaItinerario(Itinerario it)
{
}

void CityExplorer::creaFermata(String nome, Posizione posizione)
{
}

void CityExplorer::aggiungiFermataLinea(String codiceFermata, String codiceLinea, String direzione, int numeroFermataPrecedente, int intervalli)
{
}

void CityExplorer::creaCorsa(String codiceLinea, String direzione, String codiceCalendario, Array<Orario> orariFermate)
{
}

void CityExplorer::importaRete(String cartella)
{
}

void CityExplorer::sostituisciRete(ControllerRete nuovaRete)
{
}

void CityExplorer::visitaRete(VisitatoreRete v)
{
}

void CityExplorer::visitaLinea(String codiceLinea, VisitatoreRete v)
{
}

void CityExplorer::rimuoviFermataPercorso(String codiceLinea, String direzione, String codiceFermata)
{
}

List<PercorsoLinea> CityExplorer::eliminaFermata(String codiceFermata)
{
	return 0;
}

void CityExplorer::confermaEliminazioneFermata()
{
}

void CityExplorer::eliminaCorsa(String codiceLinea, String direzione, String codiceCorsa)
{
}

void CityExplorer::eliminaPercorsoLinea(String codiceLinea, String direzione)
{
}

void CityExplorer::eliminaLinea(String codiceLinea)
{
}
