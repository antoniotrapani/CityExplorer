#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "TrattaMezzo.h"


const Orario& TrattaAPiedi::getOrarioInizio() const{
	return orarioInizio;

}


const Orario& TrattaAPiedi::getOrarioFine() const{
	return orarioFine;

}


List<Posizione> TrattaMezzo::geometria()
{
	return 0;
}

List<Proprieta> TrattaMezzo::proprieta()
{
	return 0;
}
