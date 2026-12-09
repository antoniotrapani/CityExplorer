// UtenteOspite.h
#ifndef UTENTEOSPITE_H
#define UTENTEOSPITE_H

#include <memory>

#include "Utente.h"
#include "RichiestaViaggio.h"   

class UtenteOspite : public Utente {
private:
    std::unique_ptr<RichiestaViaggio> richiestaCorrente;  
public:
    UtenteOspite() = default;
    RichiestaViaggio& creaRichiesta(const Posizione& partenza,const Posizione& arrivo,const Orario & orarioPartenza,const  CriterioOttimizzazione & criterio,const  int distanzaMaxPiedi, const Data& d)override
    {
        richiestaCorrente = std::make_unique<RichiestaViaggio>(partenza, arrivo, orarioPartenza, criterio, distanzaMaxPiedi, d);
        return *richiestaCorrente;
    }
    bool registrato() const override { return false; }
    bool verificaAmministratore() const override { return false; }
};

#endif