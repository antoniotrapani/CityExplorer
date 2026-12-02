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
	int codice;

	std::string nomeFermata;

	Posizione posizione;


public:
	void Fermata::Fermata(std::string codice, std::string nome, Posizione posizione);

	std::string getCodice();

	std::string getNome();

	Posizione getPosizione();

}
#endif

