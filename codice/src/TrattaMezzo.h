#ifndef TRATTA_MEZZO_H
#define TRATTA_MEZZO_H

#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "Corsa.h"
#include "Fermata.h"
#include "List.h"
#include "Posizione.h"
#include "Proprieta.h"

class TrattaMezzo: public Tratta
{
private:

	Orario orarioInizio;

	Orario orarioFine;
	Corsa corsa;

	Fermata fermataDiscesa;

	Fermata fermataSalita;


public:

	const Orario& getOrarioInizio() const;

	const Orario & getOrarioFine() const;

	const Corsa & getCorsa() const;

	const Fermata & getFermataSalita const();

	const Fermata & getFermataDiscesa const();


	List<Posizione> geometria();

	List<Proprieta> proprieta();

};
#endif
