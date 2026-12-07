#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "PercorsoLinea.h"
#include "Eccezioni.h"

PercorsoLinea::PercorsoLinea(std::string codicePercorso, std::vector<Fermata*>f)
{
    if(f.size() < 2)
    {
        throw PercorsoNonValido();
    }
    PercorsoLinea::codicePercorso = std::move(codicePercorso);
    PercorsoLinea::fermate = std::move(f);
}

//inserisco ordinato, l'ordine è secondo l'orario di arrivo alla prima fermata, ovvero Corsa::fermate[0].orario_arrivo;
const std::string& PercorsoLinea::creaCorsa(const Calendario* calendario, const std::vector<orariPassaggi>& orariFermate)
{  
    //inserisco ordinato, l'ordine è secondo l'orario di arrivo alla prima fermata, ovvero Corsa::fermate[0].orario_arrivo;
    //crea
    //inserisciordinato
    auto C = std::make_unique<Corsa>(calendario, orariFermate, fermate);
    inserisciCorsaOrdinato(std::move(C));
    return C->getCodice();
}

const std::string& PercorsoLinea::getNomeFermataInizio() const
{
    return fermate[0]->getNome();
}

const std::string& PercorsoLinea::getNomeFermataFine() const
{
    return fermate[fermate.size()-1]->getNome();
}

const std::string& PercorsoLinea::getCodice() const{
    return codicePercorso;
}

const std::size_t& PercorsoLinea::getNumeroFermate() const
{
    return fermate.size();
}


const std::string & PercorsoLinea::inserisciFermata(Fermata* f,const int& numeroFermataPrecedente,const orariPassaggi& intervalli){
    
    //prima vedo se la fermata è già presente nel percorso //una fermata non può comparire due volte nello stesso percorso
    for(std::size_t i=0;i<fermate.size();i++){
        if(f->getCodice()==fermate[i]->getCodice()){
            throw ElementoGiaPresente("Errore: il percorso linea "+ codicePercorso +"contiene già la fermata",f->getCodice());
        }
    }

    //controllo se il numeroFermataPrecedente non sia maggiore di size di fermate
    if(numeroFermataPrecedente >= fermate.size()){
        throw PosizioneNonValida();
    }

    //inserisco la fermata in ordine 

    //se la devo inserire in testa potrei avere problemi sul vettore delle corse riguardo l'ordinamento
    if(numeroFermataPrecedente==0){
        fermate.insert(fermate.begin()+numeroFermataPrecedente,f);
    }
    else{
        fermate.insert(fermate.begin()+numeroFermataPrecedente+1,f);
    }
}
