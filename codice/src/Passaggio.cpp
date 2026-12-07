#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "Passaggio.h"


Passaggio::Passaggio(const std::string& codice,Fermata* f,const Orario orarioArrivo,const Orario orarioPartenza)
{
    Passaggio::codice = codice;
    Passaggio::fermata = f;
    Passaggio::orarioArrivo = orarioArrivo;
    Passaggio::orarioPartenza = orarioPartenza;
}

const Orario& Passaggio::getOrarioArrivo() const
{
    return orarioArrivo;
}
const Orario& Passaggio::getOrarioPartenza() const
{
    return orarioPartenza;
}

void Passaggio::trasla(const int & intervallo){
    orarioArrivo= orarioArrivo + intervallo;
    orarioPartenza= orarioPartenza + intervallo;
}

const Fermata* Passaggio::getFermata() const{
    return fermata;
}