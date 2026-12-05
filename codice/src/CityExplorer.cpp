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
	if(utenti.cercaUtente(email)){
		throw ElementoGiaPresente("Utente con email :",email);
	}

	//TODO: non dovrebbe chiederti email dato che la può prendere direttamente dall'utente
	utenti.inserisciUtente(std::make_unique<UtenteRegistrato>(nome,cognome,email,calcolaHash(password)),email);

}

void CityExplorer::accedi(std::string email, std::string password)
{
	UtenteRegistrato* temp = utenti.cercaUtente(email);
	if(temp->autentica(password)){
		utenteCorrente= temp;
	}
	throw CredenzialiNonValide();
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

const std::string& CityExplorer::creaFermata(std::string nome, Posizione posizione)
{

	try{
		std::string cod;
		cod=rete.creaFermata(std::move(nome),std::move(posizione));
		return cod;
	}catch(std::exception& e){
		throw e;
	}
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

TipoUtente CityExplorer::getTipoUtente(){
	if(utenteCorrente->verificaAmministratore()){
		return TipoUtente::amministratore;
	}
	if(utenteCorrente->registrato()){
		return TipoUtente::registrato;
	}
	return TipoUtente::ospite;
}
