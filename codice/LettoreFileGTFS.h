#ifndef LETTORE_FILE_G_T_F_S_H
#define LETTORE_FILE_G_T_F_S_H

#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "LettoreCSV.h"
#include "Contesto.h"

class LettoreFileGTFS
{
protected:
	_ void elaboraRiga(LettoreCSV csv, Contesto ctx);

	void concludi(Contesto ctx);

public:
	void leggi(std::string file);

};
#endif
