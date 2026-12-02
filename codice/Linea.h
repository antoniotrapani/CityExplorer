#ifndef LINEA_H
#define LINEA_H

#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "TipoMezzo.h"
#include "Array.h"
#include "PercorsoLinea.h"
#include "Fermata.h"
#include "Intervalli.h"
#include "Calendario.h"
#include "Orario.h"
#include "List.h"
#include "VisitatoreRete.h"

class Linea
{
private:
	std::string codice;

	std::string nome;

	TipoMezzo tipoMezzo;

	Array<PercorsoLinea> -percorsi;


public:
	void getCodiceLinea();

	void getNome();

	void getTipoMezzo();

	void getNumeroPercorsi();

	void getNumeroCorse();

	void getPercorso(std::string direzione);

	void aggiungiFermata(Fermata f, std::string direzione, int numeroFermataPrecedente, Intervalli intervalli);

	void creaCorsa(std::string direzione, Calendario calendario, Array<Orario> orariFermate);

	void rimuoviFermata(std::string direzione, std::string codiceFermata);

	void eliminaCorsa(std::string direzione, std::string codiceCorsa);

	void eliminaPercorsoLinea(std::string direzione);

	void checkUsoFermata(std::string codiceFermata, List<PercorsoLinea>& usi);

	void accetta(VisitatoreRete v);

};
#endif
