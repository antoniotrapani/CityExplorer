#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>


#include "ControllerRete.h"
#include "Eccezioni.h"



Fermata* ControllerRete::cercaFermata(const std::string& codice){

    //find ritorna un iteratore della mappa
    auto iteratore= fermate.find(codice);
    if(iteratore!=fermate.end()){ //se ha trovato qualcosa
        Fermata* ris= iteratore->second.get();
        return ris;
    }
    return nullptr;
}

const std::string& ControllerRete::creaFermata(const std::string & nome,const Posizione& posizione)
{
    std::string codice= creaCodiceFermata(nome);
    if(cercaFermata(codice)){
        throw ElementoGiaPresente("Fermata con codice :",codice);
    }

    fermate.emplace(codice,std::make_unique<Fermata>(codice,std::move(nome),std::move(posizione)));
    notifica();
    return codice;

    
}

const std::string& ControllerRete::creaCorsa(const std::string& codiceLinea, const std::string& codicePercorso, const std::string& codiceCalendario, const std::vector<orariPassaggi>&orariFermate)
{
    auto iteratore = calendari.find(codiceCalendario);
    if(iteratore != calendari.end())
    {
        Calendario* C = iteratore->second.get();
        auto iter = linee.find(codiceLinea);
        if(iter != linee.end())
        {
            Linea* l = iter->second.get();
            try{
                std::string cod = l->creaCorsa(std::move(codicePercorso), C, std::move(orariFermate));
                notifica();
                return cod;
            } catch(std::exception& e)
            { 
                throw e;
            }
        }
        throw NonEsiste("La linea di codice"+codiceLinea);
    }
        throw NonEsiste("Il calendario di codice"+codiceCalendario);
}

const std::size_t& ControllerRete::getNumeroFermate(const std::string& codLinea, const std::string& codPercorso) const{
    auto iteratore= linee.find(codLinea);
    if(iteratore != linee.end()){
        Linea* L = iteratore->second.get();
        try{
            return L->getNumeroFermate(codPercorso);
        } catch(std::exception& e)
        {
            throw e;
        }
    }
    throw NonEsiste("La linea di codice"+ codLinea);
}

void ControllerRete::inserisciFermataAPercorso(const std::string& codLinea, const std::string& codPercorso, const std::string& codFermata,int& numeroFermataPrecedente, int tPrec,int tSucc){
    //cerco la linea e chiamo inseriscFermataAPercorso
    auto iteratore= linee.find(codLinea);

    if(iteratore !=linee.end()){
        Linea* L= iteratore->second.get();
    
        auto iteratoreFermate =fermate.find(codFermata);
        if(iteratoreFermate != fermate.end()){
            Fermata* F=iteratoreFermate->second.get();
            L->inserisciFermataAPercorso(codPercorso,F,numeroFermataPrecedente,tPrec,tSucc);
            notifica(); //forza il refresh del grafo
        }
        else{
            throw NonEsiste("La fermata con codice"+ codFermata);
        }
    }
    else{
        throw NonEsiste("La linea di codice"+ codLinea);
    }
    
    

    
    
}

std::shared_ptr<const GrafoRete> ControllerRete::costruisciGrafo() const{

    VisitatoreGrafo vis;

    for(const auto&[codice,fermata] :fermate){
        fermata->accetta(vis);
    }

    // se devo usare una struttura dati diversa devo cambiare questo for
    for(const auto & it:linee){
        it.second->accetta(vis);
    }

    return vis.risultatoCreazione();

}

void ControllerRete::aggiungiOsservatore(OsservatoreRete* o)
{
    osservatori.push_back(o);
}

void ControllerRete::rimuoviOsservatore(OsservatoreRete* o)
{
    osservatori.erase(std::remove(osservatori.begin(), osservatori.end(), o),osservatori.end());
}

const Posizione ControllerRete::cercaLuogo(std::string& nomeLuogo)
{
	auto it = luoghi.find(nomeLuogo);
	if(it != luoghi.end())
	{
		Luogo* l = it->second.get();
		return l->getPosizione();
	}
	else
		throw NonEsiste("Il luogo di nome"+nomeLuogo);

}
Calendario* ControllerRete::cercaCalendario(const std::string & codice)const{
    auto it= calendari.find(codice);
    if(it==calendari.end()){
        throw ElementoNonTrovato("Calendario inesistente: "+codice);
    return it->second.get();
    }
}

Linea* ControllerRete::cercaLinea(const std::string & codice)const{
    auto it= linee.find(codice);
    if(it==linee.end()){
        throw ElementoNonTrovato("Linea inesistente:"+codice);
    }
    return it->second.get();
}

//restituisce vero se lo trova altrimenti falso
bool ControllerRete::checkCalendario(const std::string & codice){
    return calendari.find(codice)!=calendari.end();
}

bool ControllerRete::checkLinea(const std::string & codice){
    return linee.find(codice)!=linee.end();
}

void ControllerRete::creaFermataGTFS(const std::string& codiceFermata,const std::string& nome,const Posizione& posizione){
    auto it= fermate.find(codiceFermata);
    if(it==fermate.end()){
        fermate.emplace(codiceFermata,std::make_unique<Fermata>(codiceFermata,nome,posizione));
        return;
    }
    throw ElementoGiaPresente("Fermata già presente: ",codiceFermata);
}


void ControllerRete::creaCalendarioGTFS(const std::string& codiceCalendario,const std::array<bool,7>& giorniAttivo, const Data& dataInizio, const Data& dataFine){
    if(checkCalendario(codiceCalendario)){
        throw ElementoGiaPresente("Calendario già presente",codiceCalendario);
    }
    calendari.emplace(codiceCalendario,std::make_unique<Calendario>(codiceCalendario,dataInizio,dataFine,giorniAttivo));
}

void ControllerRete::aggiungiEccezioneCalendarioGTFS(const std::string& codiceCalendario, const Data& data, bool attivo){
    try{
        Calendario * cale = cercaCalendario(codiceCalendario);
        if(attivo)
        {
            cale->aggiungiEccezione(data,TipoEccezione::aggiunto);
            return;
        }   
        else{
            cale->aggiungiEccezione(data,TipoEccezione::rimosso);
            return;
        }
    }catch(std::exception& e){
        throw e;
    }
}

void ControllerRete::creaLineaGTFS(const std::string& codice, const std::string& nome, TipoMezzo mezzo){
    
    if(checkLinea(codice)){
        throw ElementoGiaPresente("Linea già presente:",codice);
    }

    linee.emplace(codice,std::make_unique<Linea>(codice,nome,mezzo));
}

void ControllerRete::creaPercorsoLineaGTFS(const std::string& codiceLinea, const std::string& codicePercorso, const std::vector<std::string>& codiciFermate){

    try{
        Linea* l= cercaLinea(codiceLinea);
        std::vector<Fermata*> vettoreFermate;
        vettoreFermate.reserve(codiciFermate.size());
        for(const std::string& codiceFermata:codiciFermate){
            vettoreFermate.push_back(cercaFermata(codiceFermata));
        }
        l->creaPercorso(codicePercorso,std::move(vettoreFermate));
    }catch(std::exception& e){
        throw e;
    }
}


void ControllerRete::creaCorsaGTFS(const std::string& codiceLinea, const std::string& codicePercorso,const std::string& codiceCorsa, const std::string& codiceCalendario, const std::vector<orariPassaggi>&orariFermate){

    try{
        Linea* l= cercaLinea(codiceLinea);
        PercorsoLinea* p=l->cercaPercorso(codicePercorso);
        Calendario* c= cercaCalendario(codiceCalendario);

        p->creaCorsaGTFS(codiceCorsa,c,std::move(orariFermate));

    }catch(std::exception & e){
        throw e;
    }

}


