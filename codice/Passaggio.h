#ifndef PASSAGGIO_H
#define PASSAGGIO_H

#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "Orario.h"
#include "Fermata.h"
#include "VisitatoreRete.h"

class Passaggio
{
private:
	int codice;

	Orario orarioArrivo;

	Orario orarioPartenza;

	Fermata -fermata;


public:
	void Passaggio(Fermata f, Orario orarioArrivo, Orario orarioPartenza);

	void accetta(VisitatoreRete v);

};
#endif
