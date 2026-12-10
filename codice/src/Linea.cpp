#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "Linea.h"
#include "Eccezioni.h"


const std::string& Linea::creaCorsa(const std::string& codicePercorso, const Calendario* calendario, const std::vector<orariPassaggi>& orariFermate)
{
    for(std::size_t i = 0; i<percorsi.size(); i++)
    {
        if(percorsi[i]->getCodice() == codicePercorso)
            return  percorsi[i]->creaCorsa(calendario, std::move(orariFermate));
    }
    throw NonEsiste("Il percorso con codice: "+codicePercorso);
}

const std::size_t& Linea::getNumeroFermate(const std::string& codicePercorso) const{
    for(std::size_t i = 0; i<percorsi.size(); i++)
    {
        if(percorsi[i]->getCodice() == codicePercorso)
            return  percorsi[i]->getNumeroFermate();
    }
    throw NonEsiste("Il percorso con codice: "+codicePercorso);
}

 void Linea::inserisciFermataAPercorso(const std::string& codicePercorso, Fermata * f,const int& numeroFermataPrecedente, int tPrec, int tSucc){
    
    //cerco il percorso 
    for(std::size_t i=0;i<percorsi.size();i++){
        if(percorsi[i].get()->getCodice()==codicePercorso){
            try{
                percorsi[i].get()->inserisciFermata(f,numeroFermataPrecedente,tPrec,tSucc);
                return;   
            }catch(std::exception& e){
                throw e;
            }
            
        }
    }
    //qui fuori vuol dire che non ho trovato il percorso
    throw NonEsiste("\nIl percorso"+codicePercorso+"non appartiene alla linea"+codice);
}

void Linea::accetta(VisitatoreRete& v) const
{
    if (v.visita(*this))
        for (const auto& p : percorsi)
            p->accetta(v);
}

const std::string& Linea::getCodice() const{
    return codice;
}

const TipoMezzo& Linea::getTipoMezzo() const{
    return tipoMezzo;
}

<<<<<<< HEAD
const PercorsoLinea* Linea::cercaPercorso(std::string& codicePercorso)
{
    for(std::size_t i = 0; i<percorsi.size(); i++)
    {
        if(percorsi[i].get()->getCodice() == codicePercorso)
            return percorsi[i].get();
    }
    throw NonEsiste("Il percorso di codice"+codicePercorso);
}
=======
void Linea::creaPercorso(const std::string & codicePercorso, const std::vector<Fermata*> fermate){
    bool differenza=false;
    for(std::size_t i=0;i<percorsi.size();i++){
        differenza=false;

        if(percorsi[i].get()->getCodice()!= codicePercorso){
            differenza=true;
        }
        auto vettore=percorsi[i].get()->getFermate();

        //vedo se il percorso è uguale a qualsiasi altro percorso controllando se hanno le stesse fermate
        for(std::size_t j=0;j<vettore.size();j++){
            if(fermate[j]->getCodice()!=vettore[j]->getCodice()){
                differenza= true;
                break;
            }
        }
    }
    if(differenza==false){
        throw ElementoGiaPresente("Il percorso è già presente",codicePercorso);
    }
    else{
        try{
            percorsi.push_back(std::make_unique<PercorsoLinea>(codicePercorso,fermate));
        }catch(std::exception& e){
            throw e;
        }
        
    }
}

>>>>>>> dario1
