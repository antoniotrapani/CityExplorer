#ifndef VISITATORE_TRATTE_H
#define VISITATORE_TRATTE_H

#include"TrattaAPiedi.h"
#include"TrattaMezzo.h"

class VisitatoreTratte{

    public:
        virtual void visita(const TrattaAPiedi&)=0;
        virtual void visita(const TrattaMezzo&)=0;
        virtual ~VisitatoreTratte()=default;
    private:
};

#endif