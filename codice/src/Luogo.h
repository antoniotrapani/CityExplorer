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
	Posizione posizione;
	std::string categoria;
	std::string nome;

public:
	Luogo(Posizione p, std::string ca, std::string nome):posizione(p), categoria(categoria), nome(nome){};
	const Posizione& getPosizione()const{return posizione;};
	const std::string& getCategoria()const{return categoria;};
	const std::string& getNome()const{return nome;};
};
#endif
