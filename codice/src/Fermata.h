#ifndef FERMATA_H
#define FERMATA_H

#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "Posizione.h"
#include "VisitatoreRete.h"

struct infoFermata{
	std::string codiceFermata;
	std::string nomeFermata;
	Posizione pos;
};
class Fermata
{
private:
	std::string codice;
	std::string nomeFermata;
	Posizione posizione;


public:
	Fermata(const std::string& codice,const std::string& nome,const Posizione& posizione);
	const std::string getCodice() const;
	const std::string getNome() const;
	const Posizione getPosizione() const;
	void accetta(VisitatoreRete& v) const;

};
#endif

