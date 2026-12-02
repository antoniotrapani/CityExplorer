#ifndef TRATTA_A_PIEDI_H
#define TRATTA_A_PIEDI_H

#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "Posizione.h"
#include "Tratta.h"
#include "List.h"
#include "Proprieta.h"

class TrattaAPiedi
{
private:
	Posizione partenza;

	Posizione arrivo;

	Tratta tratta;

public:
	List<Posizione> geometria();

	List<Proprieta> proprieta();

};
#endif
