#ifndef LETTORE_CORSE_H
#define LETTORE_CORSE_H

#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "LettoreCSV.h"
#include "Contesto.h"

class LettoreCorse
{
protected:
	void elaboraRiga(LettoreCSV csv, Contesto ctx);

};
#endif
