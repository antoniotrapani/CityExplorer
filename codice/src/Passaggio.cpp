#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "Passaggio.h"



Passaggio::Passaggio(std::string& codice, Fermata* f, Orario orarioArrivo, Orario orarioPartenza)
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
