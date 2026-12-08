#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "Calendario.h"

Calendario::Calendario(std::string codice, Data inizio, Data fine, std::array<bool,7> giorniAttivi):codice(codice),dataInizio(inizio),dataFine(fine),giorniAttivo(giorniAttivi){
    if(fine>inizio)
        throw DatiNonValidi("Calendario con codice"+codice);
}

bool Calendario::verificaAttivoData(const Data& d) const{
    auto it= giorniEccezioni.find(d);
    if(it!=giorniEccezioni.end()){
        return it->second == TipoEccezione::aggiunto; 
    }

    //non ho eccezioni quindi vedo se è valido normalmente
    if(d>= dataInizio&& d<= dataFine){
        return attivoIl(d.giornoSettimana());
    }
    
}

void Calendario::aggiungiEccezione(const Data& d, TipoEccezione tipo){
    giorniEccezioni[d]=tipo;
}

void Calendario::rimuoviEccezione(const Data& d){
    giorniEccezioni.erase(d);
}

const std::string& Calendario::getCodice()const{
    return codice;
}

const Data& Calendario::getDataInizio()const{
    return dataInizio;
}

const Data& Calendario::getDataFine()const{
    return dataFine;
}

bool Calendario::attivoIl(GiornoSettimana g) const
{
    return giorniAttivo[static_cast<int>(g)];
}
