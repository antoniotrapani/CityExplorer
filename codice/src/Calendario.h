#ifndef CALENDARIO_H
#define CALENDARIO_H

#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "Date.h"

class Calendario
{
private:
	std::string codice;

	bool giorniSettimana[7];

	Date dataInizio;

	Date dataFine;


public:
	void attivoIl(Date d);

};
#endif
