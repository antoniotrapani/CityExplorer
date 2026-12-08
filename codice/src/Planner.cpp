#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "Planner.h"

Planner::Planner(ControllerRete& rete)
{	
	Planner::rete = rete;
    rete.aggiungiOsservatore(this);    //iscrizione agli osservatori
}

void Planner::invalidaGrafo()
{
	flagGrafo = false;
}

Planner::~Planner()
{
    rete.rimuoviOsservatore(this);     
}

void Planner::reteModificata()
{
    flagGrafo = false;              
}

