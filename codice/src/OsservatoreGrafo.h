#ifndef OSSERVATORERETE_H
#define OSSERVATORERETE_H

class OsservatoreRete
{
public:
    virtual ~OsservatoreRete() = default;
    virtual void reteModificata() = 0;   //ogni volta che modifico la rete chiamo questa funzione
};

#endif