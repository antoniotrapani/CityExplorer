#ifndef UTENTE_H
#define UTENTE_H

#include "Posizione.h"
#include "Orario.h"
#include "CriterioOttimizzazione.h"

class RichiestaViaggio;

class Utente {
public:
    virtual ~Utente() = default;
    virtual RichiestaViaggio& creaRichiesta(const Posizione& partenza, const Posizione& arrivo,const Orario & orarioPartenza,const CriterioOttimizzazione & criterio, const int distanzaMaxPiedi, const Data& d) = 0;
    virtual bool registrato() const = 0;
     virtual bool verificaAmministratore() const { return false; }
};

#endif