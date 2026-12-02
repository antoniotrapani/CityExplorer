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
    RichiestaViaggio& creaRichiesta(const Posizione& partenza, const Posizione& arrivo, Orario orarioPartenza, CriterioOttimizzazione criterio, int distanzaMaxPiedi) override;
    bool registrato() const override { return false; }
};

#endif