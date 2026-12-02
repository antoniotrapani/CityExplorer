#ifndef CONTESTO_H
#define CONTESTO_H

#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "ControllerRete.h"
#include "HashTable.h"
#include "Fermata.h"
#include "Linea.h"
#include "Calendario.h"
#include "InfoCorsa.h"
#include "Array.h"
#include "RigaPassaggio.h"

class Contesto
{
private:
	ControllerRete rete;

	HashTable<std::string,Fermata> fermate;

	HashTable<std::string,Linea> linee;

	HashTable<std::string,Calendario> calendari;

	HashTable<std::string,InfoCorsa> corse;

	HashTable<std::string,Array<RigaPassaggio>> passaggi;


public:
	void Contesto(ControllerRete rete);

	void registra(std::string stopId, Fermata f);

};
#endif
