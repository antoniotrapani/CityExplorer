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
	std::string codice;
	Orario orarioArrivo;
	Orario orarioPartenza;
	Fermata* fermata;


public:
	Passaggio(std::string& codice, Fermata* f, Orario orarioArrivo, Orario orarioPartenza);
	const Orario& getOrarioArrivo() const;
	void accetta(VisitatoreRete v);

};
#endif
