#ifndef UTENTE_H
#define UTENTE_H

#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "Deque.h"
#include "RichiestaViaggio.h"
#include "Posizione.h"
#include "Orario.h"
#include "CriterioOttimizzazione.h"

class Utente
{
private:
	std::string nome;

	std::string cognome;

	std::string email;

	std::string passwordHash;

	Deque<RichiestaViaggio> richieste;


public:
	bool autentica(std::string password);

	RichiestaViaggio creaRichiesta(Posizione partenza, Posizione arrivo, Orario orarioPartenza, CriterioOttimizzazione criterio, int distanzaMaxPiedi);

};
#endif
