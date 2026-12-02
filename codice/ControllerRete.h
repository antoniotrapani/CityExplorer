#ifndef CONTROLLER_RETE_H
#define CONTROLLER_RETE_H

#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "HashTable.h"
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
	HashTable<std::string,Fermata> fermate;

	RBTree<std::string,Linea> linee;

	HashTable<std::string,Calendario> calendari;

	RBTree<std::string,Luogo> luoghi;

	std::string codiceFermataInEliminazione;

	List<PercorsoLinea> usiInEliminazione;


public:
	void creaFermata(std::string nome, Posizione posizione);

	void aggiungiFermata(Fermata f);

	void aggiungiLinea(Linea l);

	void aggiungiCalendario(Calendario c);

	void aggiungiFermataLinea(std::string codiceFermata, std::string codiceLinea, std::string direzione, int numeroFermataPrecedente, int Intervalli);

	void creaCorsa(std::string codiceLinea, std::string direzione, std::string codiceCalendario, Array<Orario> orariFermate);

	void cercaLinea(std::string codiceLinea);

	void accetta(VisitatoreRete v);

	void rimuoviFermataPercorso(std::string codiceLinea, std::string direzione, std::string codiceFermata);

	void eliminaFermata(std::string codiceFermata);

	void confermaEliminazioneFermata();

	void eliminaCorsa(std::string codiceLinea, std::string direzione, std::string codiceCorsa);

	void eliminaPercorsoLinea(std::string codiceLinea, std::string direzione);

	void eliminaLinea(std::string codiceLinea);

	void validaRete();

};
#endif
