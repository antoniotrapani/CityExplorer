#ifndef PERCORSO_LINEA_H
#define PERCORSO_LINEA_H

#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "Array.h"
#include "Fermata.h"
#include "Corsa.h"
#include "Intervalli.h"
#include "Calendario.h"
#include "Orario.h"
#include "VisitatoreRete.h"

class PercorsoLinea
{
private:
	std::string direzione;

	boolean capolinea;

	Array<Fermata> fermate;

	Array<Corsa> corse;


public:
	void getFermate();

	void inserisciFermata(Fermata f, int numeroFermataPrecedente, Intervalli intervalli);

	void creaCorsa(Calendario calendario, Array<Orario> orariFermate);

	void rimuoviFermata(std::string codiceFermata);

	void eliminaCorsa(std::string codiceCorsa);

	void eliminaCorse();

	void checkUsoFermata(std::string codiceFermata);

	void accetta(VisitatoreRete v);

};
#endif
