#ifndef FERMATA_H
#define FERMATA_H

#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "String.h"
#include "Posizione.h"

class Fermata
{
private:
	int codice;

	String nomeFermata;

	Posizione posizione;


public:
	void Fermata(String codice, String nome, Posizione posizione);

	String getCodice();

	String getNome();

	Posizione getPosizione();

};
#endif
