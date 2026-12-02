#ifndef TRATTA_H
#define TRATTA_H

#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "Orario.h"
#include "List.h"
#include "Posizione.h"
#include "Proprieta.h"

class Tratta
{
private:
	Orario orarioInizio;

	Orario orarioFine;


public:
	List<Posizione> geometria();

	List<Proprieta> proprieta();

};
#endif
