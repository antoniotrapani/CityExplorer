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

using namespace std;

struct FermataArricchita{
	int indice;
	int distanza;
};


class GrafoRete
{
private:
	bool valido;


public:
	vector<FermataArricchita> calcolaFermateVicine(Posizione p, int distanzaMax);

	void invalida();

};
#endif
