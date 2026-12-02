#ifndef ITINERARIO_H
#define ITINERARIO_H

#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "Orario.h"
#include "Array.h"
#include "Tratta.h"
#include "RichiestaViaggio.h"
#include "Stack.h"

using namespace std;

class Itinerario
{
private:
	Orario orarioPartenza;

	Orario orarioArrivo;

	int durata;

	int numeroCambi;

	int distanzaPiedi;

	Array<Tratta> tratte;


public:
	Itinerario(/*RichiestaViaggio richiesta,*/ vector<unique_ptr<Tratta>> tratte);

	Array<Tratta> getTratte();

};
#endif
