#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "stampaQuadroOrario.h"


void stampaQuadroOrario::StampaQuadroOrario(std::string direzione)
{
}

bool stampaQuadroOrario::visita(Linea l)
{
	return false;
}

bool stampaQuadroOrario::visita(PercorsoLinea p)
{
	return false;
}

bool stampaQuadroOrario::visita(Corsa c)
{
	return false;
}

bool stampaQuadroOrario::visita(Passaggio pa)
{
	return false;
}

std::string stampaQuadroOrario::risultato()
{
	return 0;
}
