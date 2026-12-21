#include "UtenteRegistrato.h"
#include "HashPassword.h"

UtenteRegistrato::UtenteRegistrato(const std::string& nome, const std::string& cognome, const std::string& email, const std::string& password)
{
	UtenteRegistrato::nome = nome;
	UtenteRegistrato::cognome = cognome;
	UtenteRegistrato::email = email;
	UtenteRegistrato::passwordHash = calcolaHash(password);

}

const std::string& UtenteRegistrato::getNome() const {
    return nome;
}

const std::string& UtenteRegistrato::getCognome() const {
	return cognome;
}

const std::string& UtenteRegistrato::getEmail() const {
	return email;
}

const std::string & UtenteRegistrato::getPasswordHash() const{
	return passwordHash;
}

bool UtenteRegistrato::autentica(const std::string& password) const
{
	return calcolaHash(password) == UtenteRegistrato::passwordHash;
}

RichiestaViaggio&  UtenteRegistrato::creaRichiesta(const Posizione& partenza,const Posizione& arrivo,const Orario & orarioPartenza,const  CriterioOttimizzazione & criterio,const  int distanzaMaxPiedi, const Data& d)
{

	if(richieste.size()>=5){
		richieste.pop_back();
	}


	//crea un nuovo oggetto RichiestaViaggio direttamente in memoria della coda
	richieste.emplace_front(partenza,arrivo,orarioPartenza,criterio,distanzaMaxPiedi, d);
	return richieste.front();//restituisce il riferimento alla prima istanza
}
