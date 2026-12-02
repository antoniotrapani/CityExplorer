#ifndef ESPORTATORE_G_JSON_H
#define ESPORTATORE_G_JSON_H

#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "Itinerario.h"

class EsportatoreGJson
{
private:
	std::string scriviGeoJson();

public:
	std::string esporta(Itinerario it);

};
#endif
