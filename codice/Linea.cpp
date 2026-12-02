#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "Linea.h"


void Linea::getCodiceLinea()
{
}

void Linea::getNome()
{
}

void Linea::getTipoMezzo()
{
}

void Linea::getNumeroPercorsi()
{
}

void Linea::getNumeroCorse()
{
}

void Linea::getPercorso(String direzione)
{
}

void Linea::aggiungiFermata(Fermata f, String direzione, int numeroFermataPrecedente, Intervalli intervalli)
{
}

void Linea::creaCorsa(String direzione, Calendario calendario, Array<Orario> orariFermate)
{
}

void Linea::rimuoviFermata(String direzione, String codiceFermata)
{
}

void Linea::eliminaCorsa(String direzione, String codiceCorsa)
{
}

void Linea::eliminaPercorsoLinea(String direzione)
{
}

void Linea::checkUsoFermata(String codiceFermata, List<PercorsoLinea>& usi)
{
}

void Linea::accetta(VisitatoreRete v)
{
}
