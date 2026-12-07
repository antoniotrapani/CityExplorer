#include "VisitatoreGrafo.h"

#include <utility>

#include "Fermata.h"
#include "Linea.h"
#include "PercorsoLinea.h"
#include "Corsa.h"
#include "Passaggio.h"
#include "Eccezioni.h"

bool VisitatoreGrafo::visita(const Fermata& f) 
{
    std::size_t indiceFermata = fermate.size(); //l'indice della fermata da mettere nella mappa degli indici è il prossimo valore
    fermate.push_back(infoFermata{f.getCodice(), f.getNome(), f.getPosizione()}); //aggiungo le info fermate al vettore, alla fine, stessa posizione di indice
    indiciFermate[f.getCodice()] = indiceFermata; //associo nella mappa al codice di f il suo indice
    //tra l'altro, mi basta scrivere indiciFermate[f.getCodice()] per aggiungerlo alla mappa
    return true;
}

bool VisitatoreGrafo::visita(const Linea& l)
{
    lineaCorrente = &l; //salvo la linea
    percorsoCorrente = nullptr;
    return true;
}

bool VisitatoreGrafo::visita(const PercorsoLinea& p)
{
    percorsoCorrente = &p;
    return true;
}

bool VisitatoreGrafo::visita(const Corsa& c)   
{   
    //check se non c'è la linea o il percorso
    if(lineaCorrente==nullptr || percorsoCorrente==nullptr)
        throw ErroreLogico("Visitatore Grafo: corsa visitata fuori da linea/percorso");

    //piglio indice delle corse e aggiungo la nuova corsa come su
    std::size_t indiceCorsa= corse.size();
    corse.push_back(infoCorsa{c.getCodice(),lineaCorrente->getCodice(),percorsoCorrente->getCodice(),lineaCorrente->getTipoMezzo()});
    //mi prendo il vettore di passaggi, per ogni passaggio creo una connessione fra fermata prec e successiva
    const std::vector<Passaggio> passaggi= c.getPassaggi();
    //ho n passaggi e n-1 connessioni
    for(std::size_t i=0;i+1<passaggi.size();i++){
        const Passaggio& fermataPrec= passaggi[i];
        const Passaggio& fermataSucc=passaggi[i+1];
        ConnessioneMezzo conn;
        //at lancia eccezione se non funziona
        conn.indiceFermataOrigine= indiciFermate.at(fermataPrec.getFermata()->getCodice());
        conn.indiceFermataDestinazione= indiciFermate.at(fermataSucc.getFermata()->getCodice());
        conn.oOrigine = fermataPrec.getOrarioPartenza(); //orario2 della prima, cioe quando me ne sto andando dalla prima fermata
        conn.oDestinazione = fermataSucc.getOrarioArrivo(); //orario1 della seconda, cioe quando arrivo alla seconda
        conn.indiceCorsa = indiceCorsa;
        conMezzi.push_back(conn);
    }
    return true; //non cambia nulla, tanto è foglia, potevo mettere anche false
}

std::shared_ptr<const GrafoRete> VisitatoreGrafo::risultatoCreazione(double distanzaMaxPiedi)
{
    auto grafo = std::make_shared<GrafoRete>(std::move(indiciFermate), std::move(fermate), std::move(corse), std::move(conMezzi), distanzaMaxPiedi);
    lineaCorrente = nullptr;
    percorsoCorrente = nullptr;
    return grafo;
}