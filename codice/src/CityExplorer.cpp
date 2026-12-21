#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "CityExplorer.h"


CityExplorer::CityExplorer(): rete(), planner(rete),utenti(5),ospite(),utenteCorrente(&ospite),luoghi(5){};

void CityExplorer::inizializza(const std::string& nomeCartella){
	if(inizializzato==true){
		throw ErroreLogico("sistema già inizializzato");
	}

	ArchivioSistema::importaUtenti(nomeCartella,utenti);
	ArchivioSistema::importaLuoghi(nomeCartella,luoghi);

	ImportatoreGTFS imp(rete);
	imp.importa(nomeCartella+"/gtfs");
	inizializzato=true;

}
//metodo per il singleton
CityExplorer& CityExplorer::getInstance() {
    static CityExplorer instance; 
    return instance;
}


void CityExplorer::registrazione(std::string nome, std::string cognome, std::string email, std::string password)
{
	if(utenti.cerca(email)){
		throw ElementoGiaPresente("Utente con email :",email);
	}

	//TODO: non dovrebbe chiederti email dato che la può prendere direttamente dall'utente
	utenti.inserisci(std::make_unique<UtenteRegistrato>(nome,cognome,email,calcolaHash(password)),email);

}

void CityExplorer::accedi(std::string email, std::string password)
{
	UtenteRegistrato* temp = utenti.cerca(email);
	if(temp->autentica(password)){
		utenteCorrente= temp;
	}
	throw CredenzialiNonValide();
}

const Itinerario& CityExplorer::pianificaItinerario(const Posizione &partenza,const Posizione &arrivo,const Orario &orarioPartenza, const CriterioOttimizzazione &criterio,const int distanzaMaxPiedi, const Data& d)
{
	if (!utenteCorrente){
		throw new std::runtime_error("nessun utente\n");
	}
	try{
		RichiestaViaggio& R = utenteCorrente->creaRichiesta(partenza, arrivo,orarioPartenza, criterio, distanzaMaxPiedi, d);
		const Itinerario& I = R.pianificaItinerario(planner);
		return I;
	} catch(std::exception& e)
	{
		throw e;
	}
}

const std::string& CityExplorer::creaFermata(std::string nome, Posizione posizione)
{
	if(getTipoUtente() != TipoUtente::amministratore)
		throw PermessoNegato();
	try{
		std::string cod;
		cod=rete.creaFermata(std::move(nome),std::move(posizione));
		return cod;
	}catch(std::exception& e){
		throw e;
	}
}

const std::string& CityExplorer::creaCorsa(const std::string& codiceLinea, const std::string& codicePercorso, const std::string& codiceCalendario, const std::vector<orariPassaggi>& orariFermate)
{	
	
	if(getTipoUtente() != TipoUtente::amministratore)
		throw PermessoNegato();
	try{
		const std::string& cod = rete.creaCorsa(codiceLinea, codicePercorso, codiceCalendario, orariFermate);
		return cod;

	} catch(std::exception& e)
	{
		throw e;
	}

	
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

bool CityExplorer::validaAmministratore()
{
	if(getTipoUtente() != TipoUtente::amministratore)
		return false;
	return true;
}

const std::size_t& CityExplorer::getNumeroFermateLinea(const std::string& codLinea, const std::string& codPercorso) const
{		
	try{
		return rete.getNumeroFermate(codLinea, codPercorso);
	} catch(std::exception& e)
	{
		throw e;
	}
}


void CityExplorer::aggiungiFermataAPercorso(const std::string& codLinea,const std::string& codPercorso,const std::string& codFermata, int& numeroFermataPrecedente,int tPrec, int tSucc){
	try{
		rete.inserisciFermataAPercorso(codLinea,codPercorso,codFermata,numeroFermataPrecedente,tPrec,tSucc);
	}catch(std::exception& e){
		throw e;
	}	
}

Fermata* CityExplorer::cercaFermata(const std::string& codice){
	return rete.cercaFermata(codice);
}

infoImportazione CityExplorer::importaReteSistema(const std::string& nomeCartella){
	try{
		ImportatoreGTFS importatore(rete);
		return importatore.importa(nomeCartella);
	} catch(std::exception& e)
	{
		throw e;
	}
}

void CityExplorer::esportaItinerario(const Itinerario& it,const std::string& nomeFileDestinazione){
	EsportatoreGJson esportatore;
	std::string testoEsportazione=esportatore.esporta(it);
	std::ofstream file("DatiEsportazione/"+nomeFileDestinazione);
	if(!file){
		throw NonEsiste("impossibile scrivere nel file"+nomeFileDestinazione);
	}	
	file<<testoEsportazione;
}