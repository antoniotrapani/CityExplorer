#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>
#include <unordered_set>

#include "ControllerRete.h"

using namespace std;

void ControllerRete::creaFermata(string nome, Posizione posizione)
{
    // DARIO
    //find fa già l'hashing per conto suo
    fermate.find(std::hash<std::string>{}(nome));
    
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

void ControllerRete::aggiungiFermataLinea(std::string codiceFermata, std::string codiceLinea, std::string direzione, int numeroFermataPrecedente, int Intervalli)
{
}

void ControllerRete::creaCorsa(std::string codiceLinea, std::string direzione, std::string codiceCalendario, Array<Orario> orariFermate)
{
}

void ControllerRete::cercaLinea(std::string codiceLinea)
{
}

void ControllerRete::accetta(VisitatoreRete v)
{
}

void ControllerRete::rimuoviFermataPercorso(std::string codiceLinea, std::string direzione, std::string codiceFermata)
{
}

void ControllerRete::eliminaFermata(std::string codiceFermata)
{
}

void ControllerRete::confermaEliminazioneFermata()
{
}

void ControllerRete::eliminaCorsa(std::string codiceLinea, std::string direzione, std::string codiceCorsa)
{
}

void ControllerRete::eliminaPercorsoLinea(std::string codiceLinea, std::string direzione)
{
}

void ControllerRete::eliminaLinea(std::string codiceLinea)
{
}

void ControllerRete::validaRete()
{
}
