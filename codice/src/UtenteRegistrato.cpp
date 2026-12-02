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

bool UtenteRegistrato::autentica(const std::string& password) const
{
	return calcolaHash(password) == UtenteRegistrato::passwordHash;
}

RichiestaViaggio Utente::creaRichiesta(Posizione partenza, Posizione arrivo, Orario orarioPartenza, CriterioOttimizzazione criterio, int distanzaMaxPiedi)
{
	
}
