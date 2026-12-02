#ifndef CORSA_H
#define CORSA_H

#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "String.h"
#include "Calendario.h"
#include "Array.h"
#include "Passaggio.h"
#include "Intervalli.h"
#include "Orario.h"
#include "Fermata.h"
#include "VisitatoreRete.h"

class Corsa
{
private:
	String codice;

	Calendario calendario;

	Array<Passaggio> passaggi;


private:
	void shiftaOrari(int posizione, Intervalli intervalli);

public:
	void Corsa(Calendario calendario, Array<Orario> orariFermate, Array<Fermata> fermate);

	void aggiungiFermata(Fermata f, int numeroFermataPrecedente, Intervalli intervalli);

	void rimuoviFermata(String codiceFermata);

	void accetta(VisitatoreRete v);

};
#endif
