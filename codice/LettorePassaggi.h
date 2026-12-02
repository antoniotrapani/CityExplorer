#ifndef LETTORE_PASSAGGI_H
#define LETTORE_PASSAGGI_H

#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "LettoreCSV.h"
#include "Contesto.h"

class LettorePassaggi
{
protected:
	void elaboraRiga(LettoreCSV csv, Contesto ctx);

};
#endif
