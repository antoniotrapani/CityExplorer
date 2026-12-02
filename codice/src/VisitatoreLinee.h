#ifndef VISITATORE_LINEE_H
#define VISITATORE_LINEE_H

#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "ostringstream.h"
#include "Linea.h"


class VisitatoreLinee
{
private:
	ostringstream testo;


public:
	bool visita(Linea l);

	std::string risultato();

};
#endif
