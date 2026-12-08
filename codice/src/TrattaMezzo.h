#ifndef TRATTA_MEZZO_H
#define TRATTA_MEZZO_H

#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "Corsa.h"
#include "Fermata.h"
#include "Posizione.h"
#include "Tratta.h"

class TrattaMezzo: public Tratta
{
private:

	Orario orarioInizio;

	Orario orarioFine;
	infoCorsa corsa;

	Fermata fermataDiscesa;

	Fermata fermataSalita;


public:

	TrattaMezzo(Orario inizio,Orario fine,Corsa corsa, Fermata fermata1, Fermata fermata2);

	const Orario& getOrarioInizio() const;

	const Orario & getOrarioFine() const;

	const Corsa & getCorsa() const;

	const Fermata & getFermataSalita const();

	const Fermata & getFermataDiscesa const();


	List<Posizione> geometria();

	List<Proprieta> proprieta();

	const bool verificaTrattaMezzo() override{return true;};

	const int getDistanzaAPiedi()const override{return 0;};

	const std::string getCodiceCorsa() const override{return corsa.codiceCorsa;};

};
#endif
