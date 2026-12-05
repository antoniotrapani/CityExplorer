#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "CityExplorer.h"


//metodo per il singleton
CityExplorer& CityExplorer::getInstance() {
    static CityExplorer instance; 
    return instance;
}

void CityExplorer::registrazione(std::string nome, std::string cognome, std::string email, std::string password)
{
	
}

void CityExplorer::accedi(std::string email, std::string password)
{
}

Itinerario CityExplorer::pianificaItinerario(const Posizione &partenza,const Posizione &arrivo,const Orario &orarioPartenza, const CriterioOttimizzazione &criterio,const int distanzaMaxPiedi)
{
	if (!utenteCorrente){
		throw new std::runtime_error("nessun utente\n");
	}
	RichiestaViaggio R = utenteCorrente->creaRichiesta(partenza, arrivo,orarioPartenza, criterio, distanzaMaxPiedi);

	Itinerario I = R.pianificaItinerario(planner);

	//quando ritorna I viene cancellato, quindi passo direttamente tutto I per copia
	return I;
}

void CityExplorer::esportaItinerario(Itinerario it)
{
}

void CityExplorer::creaFermata(std::string nome, Posizione posizione)
{
	rete.creaFermata(nome,posizione);
}

void CityExplorer::aggiungiFermataLinea(std::string codiceFermata, std::string codiceLinea, std::string direzione, int numeroFermataPrecedente, int intervalli)
{
}

void CityExplorer::creaCorsa(std::string codiceLinea, std::string direzione, std::string codiceCalendario, Array<Orario> orariFermate)
{
}

void CityExplorer::importaRete(std::string cartella)
{
}

void CityExplorer::sostituisciRete(ControllerRete nuovaRete)
{
}

void CityExplorer::visitaRete(VisitatoreRete v)
{
}

void CityExplorer::visitaLinea(std::string codiceLinea, VisitatoreRete v)
{
}

void CityExplorer::rimuoviFermataPercorso(std::string codiceLinea, std::string direzione, std::string codiceFermata)
{
}

List<PercorsoLinea> CityExplorer::eliminaFermata(std::string codiceFermata)
{
	return 0;
}

void CityExplorer::confermaEliminazioneFermata()
{
}

void CityExplorer::eliminaCorsa(std::string codiceLinea, std::string direzione, std::string codiceCorsa)
{
}

void CityExplorer::eliminaPercorsoLinea(std::string codiceLinea, std::string direzione)
{
}

void CityExplorer::eliminaLinea(std::string codiceLinea)
{
}
