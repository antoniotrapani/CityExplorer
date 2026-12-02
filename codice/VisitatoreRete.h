#ifndef VISITATORE_RETE_H
#define VISITATORE_RETE_H

#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "Linea.h"
#include "PercorsoLinea.h"
#include "Corsa.h"
#include "Passaggio.h"

class VisitatoreRete
{
public:
	bool visita(Linea l);

	bool visita(PercorsoLinea p);

	bool visita(Corsa c);

	bool visita(Passaggio pa);

};
#endif
