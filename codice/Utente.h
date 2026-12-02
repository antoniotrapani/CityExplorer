#ifndef UTENTE_H
#define UTENTE_H

#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "String.h"
#include "Deque.h"
#include "RichiestaViaggio.h"
#include "Posizione.h"
#include "Orario.h"
#include "CriterioOttimizzazione.h"

class Utente
{
private:
	String nome;

	String cognome;

	String -email;

	String -passwordHash;

	Deque<RichiestaViaggio> -richieste;


public:
	bool autentica(String password);

	RichiestaViaggio creaRichiesta(Posizione partenza, Posizione arrivo, Orario orarioPartenza, CriterioOttimizzazione criterio, int distanzaMaxPiedi);

};
#endif
