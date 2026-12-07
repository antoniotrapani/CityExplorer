#ifndef VISITATORERETE_H
#define VISITATORERETE_H

#include"Fermata.h"
#include"Linea.h"
#include"Corsa.h"
#include"PercorsoLinea.h"

//Pattern Visitor per la rete, la visita restituisce true se il visitatore ha bisogno di scendere nei figli, false se si ferma la
class VisitatoreRete
{
public:
    virtual ~VisitatoreRete() = default;

    virtual bool visita(const Fermata& fermata) = 0;
    virtual bool visita(const Linea& linea) = 0;
    virtual bool visita(const PercorsoLinea& percorso) = 0;
    virtual bool visita(const Corsa& corsa) = 0;
};

#endif