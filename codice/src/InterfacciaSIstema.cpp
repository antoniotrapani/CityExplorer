#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "InterfacciaSistema.h"
#include "VisitatoreLinee.h"
#include "CityExplorer.h"

InterfacciaSistema::InterfacciaSistema() : sistema(CityExplorer::getInstance()){};

//da implementare
void InterfacciaSistema::visitaLinee()
{
    VisitatoreLinee v= VisitatoreLinee();
    CityExplorer& sistema= CityExplorer::getInstance();
    //sistema.visita(v);
}

void InterfacciaSistema::visualizzaPerOrario(std::string codiceLinea, std::string direzione)
{
}


void InterfacciaSistema::registrazione(){

    std::string nome, cognome ,email, password;
    std::cout<<"inserisci nome: \n";
    std::getline(std::cin,nome);

    std::cout<<"inserisci cognome: \n";
    std::getline(std::cin,cognome);

    std::cout<<"inserisci email: \n";
    std::getline(std::cin,email);

    std::cout<<"inserisci password: \n";
    std::getline(std::cin,password);

    try{
        sistema.registrazione(nome,cognome,email,password);
        std::cout<<"registrazione avvenuta con successo\n";
    }catch(const std::exception& e){
        std::cout<<"Errore!  : "<<e.what();
    }
}

void InterfacciaSistema::accesso(){

    std::string email,password;

    std::cout<<"inserisci email: \n";
    std::getline(std::cin,email);

    std::cout<<"inserisci password: \n";
    std::getline(std::cin,password);

    try{
        sistema.accedi(email,password);
        std::cout<<"Accesso effettuato con successo \n";

         //TODO: metti le funzioni di stampa menù controllando se l'utente è amministratore o regustrato o ospite


        // if(sistema.verificaAmministratore()==true){
           
        //     sistema.stampaMenuAmministratore();
        // }

        stampaMenu();

    }catch(const std::exception& e){//qui metto const e & per evitare object slicing
        std::cout<<"Errore! : "<<e.what();
    }
}

void InterfacciaSistema::stampaMenu(){
    switch(sistema.getTipoUtente()){
        case TipoUtente::ospite:
            //stampaMenuOspite();
            break;
        case TipoUtente::registrato:
            //stampaMenuRegistrato();
            break;
        case TipoUtente::amministratore:
            //stampaMenuAmministratore();
            break;
    }
}

void InterfacciaSistema::creaFermata(){
    if(!sistema.validaAmministratore())
    {
        std::cout<<"Permesso Negato! Metodo riservato ad un amministratore";
        return;
    }
    std::string nome;
    double latitudine, longitudine;

    std::cout<<"inserisci il nome delle fermata";
    std::getline(std::cin,nome);

    std::cout<<"inserisci la latitudine della fermata";
    std::cin>>latitudine;
    
    std::cout<<"inserisci la longitudine della fermata";
    std::cin>>longitudine;

    try{
        std::string codice=sistema.creaFermata(std::move(nome),std::move(Posizione(latitudine,longitudine)));
        std::cout<<"Inserimento della fermata con codice"<<codice<<"avvenuto con successo \n";
    }catch(std::exception& e){
        std::cout<<"Errore: "<<e.what();
    }
}

void InterfacciaSistema::creaCorsa()
{   
    if(!sistema.validaAmministratore())
    {
        std::cout<<"Permesso Negato! Metodo riservato ad un amministratore";
        return;
    }
    std::string codLinea, codPercorso, codCalendario;
    int aminuti, pminuti;
    std::vector<orariPassaggi> orariFermate;
    std::cout<<"Inserisci il codice della linea per cui vuoi inserire una corsa";
    std::getline(std::cin, codLinea);
    std::cout<<"Inserisci il codice del percorso linea per cui vuoi inserire lacorsa";
    std::getline(std::cin, codPercorso);
    std::cout<<"Inserisci il codice del calendario da associare alla corsa";
    std::getline(std::cin, codCalendario);
    std::cout<<"Inserisci l'orario di arrivo alla prima fermata:";
    std::cin>>aminuti;
    std::cout<<"Inserisci l'orario di partenza dalla prima fermata:";
    std::cin>>pminuti;
    orariFermate.emplace_back(orariPassaggi(Orario(aminuti), Orario(pminuti)));
    try{
        std::size_t dim = sistema.getNumeroFermateLinea(std::move(codLinea), std::move(codPercorso));
        if(dim<2)
        {
            std::cout<<"Questo Percorso ha troppe poche fermate!";
            return;
        }
        for(std::size_t i = 0; i<dim; i++)
        {
            std::cout<<"Inserisci l'orario di arrivo alla prossima fermata:";
            std::cin>>aminuti;
            std::cout<<"Inserisci l'orario di partenza dalla prossima fermata:";
            std::cin>>pminuti;
            orariFermate.emplace_back(orariPassaggi(Orario(aminuti), Orario(pminuti)));
        } 
        sistema.creaCorsa(std::move(codLinea), std::move(codPercorso), std::move(codCalendario), std::move(orariFermate));
    }catch(std::exception& e)
    {
        std::cout<<"Errore: "<<e.what()<<"\n";
        return;
    }
}
    

void InterfacciaSistema::inserisciFermataAPercorso(){

    if(!sistema.validaAmministratore())
    {
        std::cout<<"Permesso Negato! Metodo riservato ad un amministratore";
        return;
    }
    //TODO: stampa linee
    std::string codLinea,codFermata,codPercorso;
    int numeroFermataPrecedente,tPrec,tSucc ,scelta;

    std::cout<<"inserisci il codice della linea"; 
    std::getline(std::cin, codLinea);

    std::cout<<"inserisci il codice del percorso dove vuoi aggiungere la fermata, dentro la linea"+codLinea; 
    std::getline(std::cin, codPercorso);

    std::cout<<"inserisci il codice della fermata da inserire nel percorso"+codPercorso; 
    std::getline(std::cin, codFermata);

    do{
        std::cout<<"La fermata sarà l'inizio o la fine di qualche percorso?\nDove vuoi inserire la fermata:\n 1.in testa\n 2. in mezzo\n 3. alla fine";
        std::cin>>scelta;

        try{
            switch (scelta)
            {
            case 1:
                std::cout<<"Inserisci il tempo necessario impiegato per andare dalla nuova fermata alla successiva";
                std::cin>>tSucc;
                numeroFermataPrecedente=0;
                sistema.aggiungiFermataAPercorso(codLinea,codPercorso,codFermata,numeroFermataPrecedente,0,tSucc);
                break;
            case 2:
                std::cout<<"Inserisci, rispettivamente al percorso, il numero associato alla fermata dopo cui inserire quella nuova (es. se devi inserire dopo la prima, inserisci 1)";
                std::cin>>numeroFermataPrecedente;

                std::cout<<"Inserisci il tempo necessario per arrivare dalla fermata precedente alla nuova inserita";
                std::cin>>tPrec;

                std::cout<<"inserisci ora il tempo necessario impiegato per passare dalla nuova fermata alla successiva";
                std::cin>>tSucc;
                sistema.aggiungiFermataAPercorso(codLinea,codPercorso,codFermata,numeroFermataPrecedente,tPrec,tSucc);
                break;
            case 3:
                std::cout<<"Inserisci il tempo necessario per arrivare dalla fermata precedente alla nuova inserita";
                std::cin>>tPrec;
                numeroFermataPrecedente=sistema.getNumeroFermateLinea(codLinea,codPercorso);
                sistema.aggiungiFermataAPercorso(codLinea,codPercorso,codFermata,numeroFermataPrecedente,tPrec,0);
                break;
            default:
                break;
            }
        }catch(std::exception& e){
            std::cout<<"ERRORE!"<< e.what()<<"\n";
        }
    }while(scelta >3||scelta <0);
        
}

    

void InterfacciaSistema::creaItinerario()
{
    Posizione partenza = chiediPosizione("Benvenuto! Puoi creare subito un nuovo itinerario specificando per prima cosa:\nDa dove vuoi partire?");
    Posizione arrivo = chiediPosizione("Adesso specifica: Dove vuoi arrivare?");
    int dataAnno,dataMese,dataGiorno;
    std::cout<<"Quando vuoi partire? Inserici la data in formato yy\tmm\tdd";

    std::cin>>dataAnno;
    std::cin>>dataMese;
    std::cin>>dataGiorno;

    const Data d = Data(dataAnno,dataMese,dataGiorno);

    std::cout<<"A che ora è prevista la partenza?\n";
    std::string orarioPartenza;
    std::getline(std::cin,orarioPartenza);

    std::cout<<"Quanta distanza a piedi in metri sei disposto a camminare?";
    int distMaxPiedi;
    std::cin>>distMaxPiedi;

    //per ora è solo tempo minimo, successivamente si potrà scegliere tra diverse opzioni di criteri di ottimizzazione
    try{
        Itinerario i = sistema.pianificaItinerario(partenza,arrivo,Orario(orarioPartenza),CriterioOttimizzazione::TEMPO_MINIMO,distMaxPiedi, d);
        std::string msg = i.stampaItinerario();
        std::cout<<"vuoi esportare l'itinerario in un file di testo GeoJSON?\n\t1. Sì\n\t2.Sto bene così grazie";
        int scelta;
        std::cin>>scelta;
        if(scelta==1){
            std::cout<<"Indica il nome del file da salvare";
            std::string buffer;
            std::getline(std::cin,buffer);
            sistema.esportaItinerario(i,buffer);
        }
    } catch(std::exception& e)
    {
        std::cout<<"ERRORE NELLA CREAZIONE DELL'ITINERARIO!"<<e.what();
    }

}

void InterfacciaSistema::importaRete()
{   
    if(!sistema.validaAmministratore())
    {
        std::cout<<"Permesso Negato! Metodo riservato ad un amministratore";
        return;
    }
    int scelta = 0;
    std::cout<<"Hai un path specifico da cui importare?\n\t1.Per inserire il path assoluto da cui importare;\n\t2.Import dalla cartella di base";
    std::cin>>scelta;
    std::string nomeCartella = "dati";
    if(scelta == 1)
    {
        std::cout<<"Inserisci il path assoluto da cui importare";
        std::getline(std::cin, nomeCartella);
    }
    try{
        infoImportazione info = sistema.importaReteSistema(nomeCartella);
        std::cout << "Importate " << info.numFermate << " fermate, " << info.numLinee << " linee, " << info.numPercorsi << " percorsi, " << info.numCorse << " corse (" << info.numCorseScartate << " scartate)\n";
        std::cout<<"------------------------------------------------------------------";
        std::cout<<"\nAVVISI GENERATI:\n";
        for (const std::string& a : info.avvisi)
            std::cout << "  - " << a << "\n";
    } catch(std::exception& e)
    {
        std::cout<<"ERRORE IMPORTAZIONE!"<<e.what();
    }
    
}


    
