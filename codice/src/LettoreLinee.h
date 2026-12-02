#ifndef LETTORE_LINEE_H
#define LETTORE_LINEE_H

#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "LettoreCSV.h"
#include "Contesto.h"

class LettoreLinee
{
protected:
	void elaboraRiga(LettoreCSV csv, Contesto ctx);

};
#endif
