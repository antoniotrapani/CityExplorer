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

void Linea::getPercorso(std::string direzione)
{
}

void Linea::aggiungiFermata(Fermata f, std::string direzione, int numeroFermataPrecedente, Intervalli intervalli)
{
}

void Linea::creaCorsa(std::string direzione, Calendario calendario, Array<Orario> orariFermate)
{
}

void Linea::rimuoviFermata(std::string direzione, std::string codiceFermata)
{
}

void Linea::eliminaCorsa(std::string direzione, std::string codiceCorsa)
{
}

void Linea::eliminaPercorsoLinea(std::string direzione)
{
}

void Linea::checkUsoFermata(std::string codiceFermata, List<PercorsoLinea>& usi)
{
}

void Linea::accetta(VisitatoreRete v)
{
}
