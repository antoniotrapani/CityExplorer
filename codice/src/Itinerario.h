#ifndef ITINERARIO_H
#define ITINERARIO_H

#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "Orario.h"
#include "Tratta.h"
#include "RichiestaViaggio.h"



class Itinerario
{
private:
	Orario orarioPartenza;

	Orario orarioArrivo;

	int durata;

	int numeroCambi;

	int distanzaPiedi;

	std::vector<std::unique_ptr<Tratta>> tratte;


public:
	Itinerario(Orario orarioPartenza,Orario orarioArrivo, int durata, int numeroCambi, int distanzaPiedi, std::vector<std::unique_ptr<Tratta>> tratte);

	Array<Tratta> getTratte();

};
#endif
