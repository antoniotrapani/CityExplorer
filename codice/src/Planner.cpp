#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "Planner.h"

const GrafoRete& Planner::ricostruisciGrafo()
{
	if(!flagGrafo)
	{
		rete.costruisciGrafo();
		flagGrafo = true;
	}
	return *grafo;
}

void Planner::invalidaGrafo()
{
	flagGrafo = false;
}