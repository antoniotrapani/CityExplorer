#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "PercorsoLinea.h"
#include "Eccezioni.h"

PercorsoLinea::PercorsoLinea(std::string codicePercorso, std::vector<Fermata*>f)
{
    if(f.size() < 2)
    {
        throw PercorsoNonValido();
    }
    PercorsoLinea::codicePercorso = std::move(codicePercorso);
    PercorsoLinea::fermate = std::move(f);
}

//inserisco ordinato, l'ordine è secondo l'orario di arrivo alla prima fermata, ovvero Corsa::fermate[0].orario_arrivo;
const std::string& PercorsoLinea::creaCorsa(const Calendario* calendario, const std::vector<orariPassaggi>& orariFermate)
{  
    //inserisco ordinato, l'ordine è secondo l'orario di arrivo alla prima fermata, ovvero Corsa::fermate[0].orario_arrivo;
    //crea
    //inserisciordinato
    auto C = std::make_unique<Corsa>(calendario, orariFermate, fermate);
    inserisciCorsaOrdinato(std::move(C));
    return C->getCodice();
}

const std::string& PercorsoLinea::getNomeFermataInizio() const
{
    return fermate[0]->getNome();
}

const std::string& PercorsoLinea::getNomeFermataFine() const
{
    return fermate[fermate.size()-1]->getNome();
}

const std::string& PercorsoLinea::getCodice() const{
    return codicePercorso;
}

const std::size_t PercorsoLinea::getNumeroFermate() const
{
    return fermate.size();
}

void PercorsoLinea::inserisciFermata(Fermata* f, std::size_t numeroFermataPrecedente, int tPrec, int tSucc)
{
    //se c'è gia diamo errore
    for (const Fermata* g : fermate)
        if (g == f)
            throw ElementoGiaPresente("Errore: il percorso " + codicePercorso + " contiene già la fermata", f->getCodice());

    //se ho messo più della fine
    if (numeroFermataPrecedente > fermate.size())
        throw PosizioneNonValida();

    bool inTesta = (numeroFermataPrecedente == 0);
    bool inCoda  = (numeroFermataPrecedente == fermate.size());

    //check se sto inserendo in testa o in coda
    if ((!inTesta && tPrec <= 0) || (!inCoda && tSucc <= 0))
        throw OrariNonValidi();

    // faccio prima insert della fermata in modo ordinato nel mio array di fermate
    fermate.insert(fermate.begin() + numeroFermataPrecedente, f);

    //poi, per ogni corsa, chiamo il metodo che aggiunge la fermata alla suaa lista di passaggi
    for (auto& c : corse)
        c->aggiungiFermata(f, numeroFermataPrecedente, tPrec, tSucc);
}

void PercorsoLinea::accetta(VisitatoreRete& v) const
{
    if (v.visita(*this))
        for (const auto& c : corse)
            c->accetta(v);
}

<<<<<<< HEAD
bool PercorsoLinea::cercaCorsa(const std::string& codice) const
{
    for(std::size_t i = 0; i<corse.size(); i++)
		{
            if(corse[i].get()->getCodice() == codice)
                return true;
		}
    return false;

}

=======
const std::vector<Fermata*>& PercorsoLinea::getFermate()const{
    return fermate;
>>>>>>> dario1
}