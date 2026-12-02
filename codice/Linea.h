#ifndef LINEA_H
#define LINEA_H

#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "String.h"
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
	String codice;

	String nome;

	TipoMezzo tipoMezzo;

	Array<PercorsoLinea> -percorsi;


public:
	void getCodiceLinea();

	void getNome();

	void getTipoMezzo();

	void getNumeroPercorsi();

	void getNumeroCorse();

	void getPercorso(String direzione);

	void aggiungiFermata(Fermata f, String direzione, int numeroFermataPrecedente, Intervalli intervalli);

	void creaCorsa(String direzione, Calendario calendario, Array<Orario> orariFermate);

	void rimuoviFermata(String direzione, String codiceFermata);

	void eliminaCorsa(String direzione, String codiceCorsa);

	void eliminaPercorsoLinea(String direzione);

	void checkUsoFermata(String codiceFermata, List<PercorsoLinea>& usi);

	void accetta(VisitatoreRete v);

};
#endif
