#ifndef GRAFO_RETE_H
#define GRAFO_RETE_H

#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "List.h"
#include "Fermata.h"
#include "Posizione.h"

class GrafoRete
{
private:
	bool -valido;


public:
	List<Fermata> calcolaFermateVicine(Posizione p, int distanzaMax);

	void invalida();

};
#endif
