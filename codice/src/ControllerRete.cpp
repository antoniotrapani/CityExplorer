#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>


#include "ControllerRete.h"
#include "Eccezioni.h"



Fermata* ControllerRete::cercaFermata(const std::string& codice){

    //find ritorna un iteratore della mappa
    auto iteratore= fermate.find(codice);
    if(iteratore!=fermate.end()){ //se ha trovato qualcosa
        Fermata* ris= iteratore->second.get();
        return ris;
    }
    return nullptr;
}

const std::string& ControllerRete::creaFermata(const std::string & nome,const Posizione& posizione)
{
    std::string codice= creaCodice(nome);
    if(cercaFermata(codice)){
        throw ElementoGiaPresente("Fermata con codice :",codice);
    }

    fermate.emplace(codice,std::make_unique<Fermata>(codice,std::move(nome),std::move(posizione)));

    return codice;

    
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
