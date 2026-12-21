#ifndef UTENTEREGISTRATO_H
#define UTENTEREGISTRATO_H

#include <deque>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "Utente.h"
#include "RichiestaViaggio.h"
#include "Posizione.h"
#include "Orario.h"
#include "CriterioOttimizzazione.h"

class UtenteRegistrato : public Utente
{
private:
	std::string nome;
	std::string cognome;
	std::string email;
	std::string passwordHash;
	std::deque<RichiestaViaggio> richieste;
public:
	UtenteRegistrato(const std::string& nome, const std::string& cognome, const std::string& email, const std::string& password);
	const std::string& getNome() const;
	const std::string& getCognome() const;
	const std::string& getEmail() const;
	const std::string & getPasswordHash() const;
	bool autentica(const std::string& password) const;
	RichiestaViaggio& creaRichiesta(const Posizione& partenza,const Posizione& arrivo,const Orario & orarioPartenza,const CriterioOttimizzazione & criterio,const  int distanzaMaxPiedi, const Data& data);
	bool registrato() const override { return true; }
};

#endif
