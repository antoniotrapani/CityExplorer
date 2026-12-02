#ifndef CALENDARIO_H
#define CALENDARIO_H

#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "String.h"
#include "Date.h"

class Calendario
{
private:
	String -codice;

	bool giorniSettimana[7];

	Date dataInizio;

	Date dataFine;


public:
	void attivoIl(Date d);

};
#endif
