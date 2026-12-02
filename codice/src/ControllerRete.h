#ifndef CONTROLLER_RETE_H
#define CONTROLLER_RETE_H

#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "HashTable.h"
#include "String.h"
#include "Fermata.h"
#include "RBTree.h"
#include "Linea.h"
#include "Calendario.h"
#include "Luogo.h"
#include "List.h"
#include "PercorsoLinea.h"
#include "Posizione.h"
#include "Array.h"
#include "Orario.h"
#include "VisitatoreRete.h"

class ControllerRete
{
private:
	HashTable<String,Fermata> fermate;

	RBTree<String,Linea> linee;

	HashTable<String,Calendario> calendari;

	RBTree<String,Luogo> luoghi;

	String codiceFermataInEliminazione;

	List<PercorsoLinea> usiInEliminazione;


public:
	void creaFermata(String nome, Posizione posizione);

	void aggiungiFermata(Fermata f);

	void aggiungiLinea(Linea l);

	void aggiungiCalendario(Calendario c);

	void aggiungiFermataLinea(String codiceFermata, String codiceLinea, String direzione, int numeroFermataPrecedente, int Intervalli);

	void creaCorsa(String codiceLinea, String direzione, String codiceCalendario, Array<Orario> orariFermate);

	void cercaLinea(String codiceLinea);

	void accetta(VisitatoreRete v);

	void rimuoviFermataPercorso(String codiceLinea, String direzione, String codiceFermata);

	void eliminaFermata(String codiceFermata);

	void confermaEliminazioneFermata();

	void eliminaCorsa(String codiceLinea, String direzione, String codiceCorsa);

	void eliminaPercorsoLinea(String codiceLinea, String direzione);

	void eliminaLinea(String codiceLinea);

	void validaRete();

};
#endif
