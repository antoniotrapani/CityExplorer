#ifndef ESPORTATORE_G_JSON_H
#define ESPORTATORE_G_JSON_H

#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "String.h"
#include "Itinerario.h"

class EsportatoreGJson
{
private:
	String scriviGeoJson();

public:
	String esporta(Itinerario it);

};
#endif
