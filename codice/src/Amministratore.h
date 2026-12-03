#ifndef AMMINISTRATORE_H
#define AMMINISTRATORE_H

#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "UtenteRegistrato.h"
#include "Posizione.h"
#include "Orario.h"
#include "Linea.h"
#include "Itinerario.h"

class Amministratore : public UtenteRegistrato
{
    public:
        bool verificaAmministratore() const override {return true;}
};
#endif

