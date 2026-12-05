#ifndef FERMATA_H
#define FERMATA_H

#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "Posizione.h"

class Fermata
{
private:
	std::string codice;

	std::string nomeFermata;

	Posizione posizione;


public:
	Fermata(const std::string& codice,const std::string& nome,const Posizione& posizione);

	std::string getCodice();

	std::string getNome();

	Posizione getPosizione();

};
#endif

