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
	Passaggio(const std::string& codice, Fermata* f,const Orario orarioArrivo,const Orario orarioPartenza);
	const Orario& getOrarioArrivo() const;
	const Orario& getOrarioPartenza() const;
	const Fermata* getFermata() const;
	//aggiunge intervallo a entrambi gli orari
	void trasla(const int& intervallo);
	void accetta(VisitatoreRete v);

};

#endif
