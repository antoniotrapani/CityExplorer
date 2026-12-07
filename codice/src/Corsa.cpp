#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "Corsa.h"

//pre condizione: le fermate seguono il percoso linea, quindi gli orari seguono ordine 
//cronologico, cioè fermata[0].orarioPartenza < fermata[1].orarioPartenza, quindi se creo
//e inserisco di fila sicuramente sto inserendo ordinato per orarioPartenza
Corsa::Corsa(std::string codice, Calendario* calendario, std::vector<orariPassaggi>& orariFermate, std::vector<Fermata*>& fermate)	
{
    Corsa::calendario = calendario;
    for(std::size_t i = 0; i<fermate.size(); i++)
    {
        std::string cod = creaCodicePassaggio();
        passaggi.emplace_back(std::move(cod), fermate[i], orariFermate[i].aOrario, orariFermate[i].pOrario);
        numeroPassaggi++;
    }
    Corsa::codice = std::move(codice);
}

const Orario& Corsa::orarioPartenza() const
{
    return passaggi[0].getOrarioArrivo();
}

const std::string& Corsa::getCodice() const
{
    return codice;
}


const std::string& Corsa::aggiungiFermata( Fermata* F, const orariPassaggi& intervalli, const int& numFermataPrecedente) {

    // se inserisco in testa ho un caso diverso
    if(numFermataPrecedente==0){
        std::string& cod= creaCodicePassaggio();
        //stiamo supponendo nessun tempo di attesa (<1minuto) e che pOrario è il tempo per arrivare alla seconda fermata
        
        for(std::size_t i=0;i<passaggi.size();i++){
        passaggi[i].trasla(intervalli.pOrario.getMinuti());
        }

        passaggi.insert(passaggi.begin(),Passaggio(cod,F,intervalli.aOrario,intervalli.aOrario));
        numeroPassaggi++;

        return cod;
    }

    Orario arrivo= passaggi[numFermataPrecedente].getOrarioArrivo().getMinuti()+intervalli.aOrario.getMinuti();
    Orario partenza =arrivo;

    //in questo caso aggiungo alla fine quindi non devo traslare
    if(numFermataPrecedente== passaggi.size()){
        std::string& cod= creaCodicePassaggio();
        passaggi.insert(passaggi.begin()+numFermataPrecedente+1,Passaggio(cod,F,arrivo,partenza));
        numeroPassaggi++;
        return cod;
    }
    //qui sono sempre dentro l'array e non posso sforare in memoria non allocata
    

    //questo è il tempo che ci mettevo per passare dalla fermata precedente a quella successiva rispetto a quella che sto inserendo
    int durataTrattaPrecedente= passaggi[numFermataPrecedente+1].getOrarioArrivo() - passaggi[numFermataPrecedente].getOrarioPartenza();
    
    //questo indica di quanto devo shiftare ogni orario dentro il vettore POTREBBE ESSERE NEGATIVO MA VA BENE 
    int delta = intervalli.aOrario.getMinuti() + intervalli.pOrario.getMinuti() - durataTrattaPrecedente;

    for(std::size_t i=numFermataPrecedente+1;i<passaggi.size();i++){
        passaggi[i].trasla(delta);
    }

    std::string& cod= creaCodicePassaggio();
    passaggi.insert(passaggi.begin()+numFermataPrecedente+1,Passaggio(cod,F,arrivo,partenza));
    numeroPassaggi++;
    return cod;
}