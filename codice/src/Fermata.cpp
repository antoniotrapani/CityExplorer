#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "Fermata.h"


Fermata::Fermata(const std::string& codice,const  std::string& nome,const Posizione & posizione)
{
	Fermata::codice= codice;
	Fermata::nomeFermata=nome;
	Fermata::posizione=posizione;
}

std::string Fermata::getCodice()
{
	return codice;
}

std::string Fermata::getNome()
{
	return nomeFermata;
}

Posizione Fermata::getPosizione()
{
	return posizione;
}
