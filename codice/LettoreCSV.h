#ifndef LETTORE_C_S_V_H
#define LETTORE_C_S_V_H

#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "String.h"

class LettoreCSV
{
public:
	void LettoreCSV(String percorsoFile);

	bool prossimaRiga();

	String campo(String colonna);

	bool haColonna(String colonna);

};
#endif
