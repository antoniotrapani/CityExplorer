#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "Corsa.h"

//pre condizione: le fermate seguono il percoso linea, quindi gli orari seguono ordine 
//cronologico, cioè fermata[0].orarioPartenza < fermata[1].orarioPartenza, quindi se creo
//e inserisco di fila sicuramente sto inserendo ordinato per orarioPartenza
Corsa::Corsa(std::string codice, Calendario* calendario, std::vector<orariPassaggi>& orariFermate, std::vector<Fermata*>& fermate)	
{
    Corsa::calendario = calendario;
    for(std::size_t i = 0; i<fermate.size(); i++)
    {
        std::string cod = creaCodicePassaggio();
        passaggi.emplace_back(std::move(cod), fermate[i], orariFermate[i].aOrario, orariFermate[i].pOrario);
    }
    Corsa::codice = std::move(codice);
}

const Orario& Corsa::orarioPartenza() const
{
    return passaggi[0].getOrarioArrivo();
}

const std::string& Corsa::getCodice() const
{
    return codice;
}

void Corsa::aggiungiFermata(Fermata* f, std::size_t numFermataPrecedente, int tPrec, int tSucc)
{
    //in testa
    if (numFermataPrecedente == 0)
    {
        Orario partenzaTesta = passaggi.front().getOrarioPartenza();   //per ip se inserisco in testa sto 
        //facendo si che dalla nuova testa si parta all'orario in cui si partiva dalla vecchia
        //in tal caso, tPrec = 0
        for (auto& p : passaggi)
            p.trasla(tSucc);
        passaggi.insert(passaggi.begin(), Passaggio(creaCodicePassaggio(), f, partenzaTesta, partenzaTesta));
        return;
    }

    // IN MEZZO o IN CODA: la precedente esiste sempre
    const Passaggio& prec = passaggi[numFermataPrecedente - 1];
    Orario arrivo = prec.getOrarioPartenza() + tPrec;

    //sto aggiungendo in mezzo
    if (numFermataPrecedente < passaggi.size())
    {
        const Passaggio& succ = passaggi[numFermataPrecedente];
        int durataTrattaPrecedente = succ.getOrarioArrivo() - prec.getOrarioPartenza();
        int delta = tPrec + tSucc - durataTrattaPrecedente;  //per ip può essere <0 se risparmio tempo

        for (std::size_t i = numFermataPrecedente; i < passaggi.size(); ++i)
            passaggi[i].trasla(delta);
    }
    //sennò, in coda inserisco e basta
    passaggi.insert(passaggi.begin() + numFermataPrecedente, Passaggio(creaCodicePassaggio(), f, arrivo, arrivo));
}

void Corsa::accetta(VisitatoreRete& v) const
{
    v.visita(*this);
}

const std::vector<Passaggio>& Corsa::getPassaggi() const
{
    return passaggi;
}