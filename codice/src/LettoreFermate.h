#ifndef LETTORE_FERMATE_H
#define LETTORE_FERMATE_H

#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "LettoreCSV.h"
#include "Contesto.h"

class LettoreFermate
{
protected:
	void elaboraRiga(LettoreCSV csv, Contesto ctx);

};
#endif
