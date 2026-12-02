#ifndef LUOGO_H
#define LUOGO_H

#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "Posizione.h"

class Luogo
{
private:
	int codice;

	Posizione posizione;

	std::string categoria;

	std::string nome;

};
#endif
