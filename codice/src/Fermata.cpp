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

const std::string Fermata::getCodice() const
{
	return codice;
}

const std::string Fermata::getNome() const
{
	return nomeFermata;
}

const Posizione Fermata::getPosizione() const
{
	return posizione;
}

void Fermata::accetta(VisitatoreRete& v) const
{
	v.visita(*this);
}