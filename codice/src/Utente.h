#ifndef UTENTE_H
#define UTENTE_H

#include "Posizione.h"
#include "Orario.h"
#include "CriterioOttimizzazione.h"

class RichiestaViaggio;

class Utente {
public:
    virtual ~Utente() = default;
    virtual RichiestaViaggio& creaRichiesta(const Posizione& partenza, const Posizione& arrivo, Orario orarioPartenza, CriterioOttimizzazione criterio, int distanzaMaxPiedi) = 0;
    virtual bool registrato() const = 0;
};

#endif