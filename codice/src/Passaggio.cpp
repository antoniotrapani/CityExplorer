#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "Passaggio.h"


Passaggio::Passaggio(Fermata* f, Orario orarioArrivo, Orario orarioPartenza)
{
    Passaggio::fermata = f;
    Passaggio::orarioArrivo = orarioArrivo;
    Passaggio::orarioPartenza = orarioPartenza;
}

void Passaggio::accetta(VisitatoreRete v)
{
}
