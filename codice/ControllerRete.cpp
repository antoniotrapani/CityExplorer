#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "ControllerRete.h"


void ControllerRete::creaFermata(String nome, Posizione posizione)
{
}

void ControllerRete::aggiungiFermata(Fermata f)
{
}

void ControllerRete::aggiungiLinea(Linea l)
{
}

void ControllerRete::aggiungiCalendario(Calendario c)
{
}

void ControllerRete::aggiungiFermataLinea(String codiceFermata, String codiceLinea, String direzione, int numeroFermataPrecedente, int Intervalli)
{
}

void ControllerRete::creaCorsa(String codiceLinea, String direzione, String codiceCalendario, Array<Orario> orariFermate)
{
}

void ControllerRete::cercaLinea(String codiceLinea)
{
}

void ControllerRete::accetta(VisitatoreRete v)
{
}

void ControllerRete::rimuoviFermataPercorso(String codiceLinea, String direzione, String codiceFermata)
{
}

void ControllerRete::eliminaFermata(String codiceFermata)
{
}

void ControllerRete::confermaEliminazioneFermata()
{
}

void ControllerRete::eliminaCorsa(String codiceLinea, String direzione, String codiceCorsa)
{
}

void ControllerRete::eliminaPercorsoLinea(String codiceLinea, String direzione)
{
}

void ControllerRete::eliminaLinea(String codiceLinea)
{
}

void ControllerRete::validaRete()
{
}
