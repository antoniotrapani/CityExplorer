#ifndef CONTESTO_H
#define CONTESTO_H

#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "ControllerRete.h"
#include "HashTable.h"
#include "String.h"
#include "Fermata.h"
#include "Linea.h"
#include "Calendario.h"
#include "InfoCorsa.h"
#include "Array.h"
#include "RigaPassaggio.h"

class Contesto
{
private:
	ControllerRete -rete;

	HashTable<String,Fermata> -fermate;

	HashTable<String,Linea> -linee;

	HashTable<String,Calendario> -calendari;

	HashTable<String,InfoCorsa> -corse;

	HashTable<String,Array<RigaPassaggio>> -passaggi;


public:
	void Contesto(ControllerRete rete);

	void registra(String stopId, Fermata f);

};
#endif
