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

public:
	virtual List<Posizione> geometria();

	virtual List<Proprieta> proprieta();

	virtual const Orario& getOrarioInizio() const;

	virtual const Orario & getOrarioFine() const;

	virtual const int  getDurata() const;

	virtual ~Tratta() =default;



};
#endif
