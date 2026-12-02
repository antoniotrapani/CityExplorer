#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "VisitatoreRete.h"


bool VisitatoreRete::visita(Linea l)
{
	return false;
}

bool VisitatoreRete::visita(PercorsoLinea p)
{
	return false;
}

bool VisitatoreRete::visita(Corsa c)
{
	return false;
}

bool VisitatoreRete::visita(Passaggio pa)
{
	return false;
}
