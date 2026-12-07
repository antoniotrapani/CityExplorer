#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "InterfacciaSistema.h"
#include "VisitatoreLinee.h"
#include "CityExplorer.h"

InterfacciaSistema::InterfacciaSistema() : sistema(CityExplorer::getInstance()){};

void InterfacciaSistema::visitaLinee()
{
    VisitatoreLinee v= VisitatoreLinee();
    CityExplorer& sistema= CityExplorer::getInstance();
    sistema.visita(v);
}

void InterfacciaSistema::visualizzaPerOrario(std::string codiceLinea, std::string direzione)
{
}


void InterfacciaSistema::registrazione(){

    std::string nome, cognome ,email, password;
    cout<<"inserisci nome: \n";
    std::getline(std::cin,nome);

    cout<<"inserisci cognome: \n";
    std::getline(std::cin,cognome);

    cout<<"inserisci email: \n";
    std::getline(std::cin,email);

    cout<<"inserisci password: \n";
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

    cout<<"inserisci email: \n";
    std::getline(std::cin,email);

    cout<<"inserisci password: \n";
    std::getline(std::cin,password);

    try{
        sistema.accedi(email,password);
        cout<<"Accesso effettuato con successo \n";

         //TODO: metti le funzioni di stampa menù controllando se l'utente è amministratore o regustrato o ospite


        // if(sistema.verificaAmministratore()==true){
           
        //     sistema.stampaMenuAmministratore();
        // }

        stampaMenu();

    }catch(const std::exception& e){//qui metto const e & per evitare object slicing
        cout<<"Errore! : "<<e.what();
    }
}

void InterfacciaSistema::stampaMenu(){
    switch(sistema.getTipoUtente()){
        case TipoUtente::ospite:
            stampaMenuOspite();
            break;
        case TipoUtente::registrato:
            stampaMenuRegistrato();
            break;
        case TipoUtente::amministratore:
            stampaMenuAmministratore();
            break;
    }
}

void InterfacciaSistema::creaFermata(){
    if(!sistema.validaAmministratore())
    {
        cout<<"Permesso Negato! Metodo riservato ad un amministratore";
        return;
    }
    std::string nome;
    double latitudine, longitudine;

    cout<<"inserisci il nome delle fermata";
    std::getline(std::cin,nome);

    cout<<"inserisci la latitudine della fermata";
    std::cin>>latitudine;
    
    cout<<"inserisci la longitudine della fermata";
    std::cin>>longitudine;

    try{
        std::string codice=sistema.creaFermata(std::move(nome),std::move(Posizione(latitudine,longitudine)));
        cout<<"Inserimento della fermata con codice"<<codice<<"avvenuto con successo \n";
    }catch(std::exception& e){
        cout<<"Errore: "<<e.what();
    }
}

void InterfacciaSistema::creaCorsa()
{   
    if(!sistema.validaAmministratore())
    {
        cout<<"Permesso Negato! Metodo riservato ad un amministratore";
        return;
    }
    std::string codLinea, codPercorso, codCalendario;
    int aminuti, pminuti;
    std::vector<orariPassaggi> orariFermate;
    cout<<"Inserisci il codice della linea per cui vuoi inserire una corsa";
    std::getline(std::cin, codLinea);
    cout<<"Inserisci il codice del percorso linea per cui vuoi inserire lacorsa";
    std::getline(std::cin, codPercorso);
    cout<<"Inserisci il codice del calendario da associare alla corsa";
    std::getline(std::cin, codCalendario);
    cout<<"Inserisci l'orario di arrivo alla prima fermata:";
    cin>>aminuti;
    cout<<"Inserisci l'orario di partenza dalla prima fermata:";
    cin>>pminuti;
    orariFermate.emplace_back(orariPassaggi(Orario(aminuti), Orario(pminuti)));
    try{
        std::size_t dim = sistema.getNumeroFermateLinea(std::move(codLinea), std::move(codPercorso));
        if(dim<2)
        {
            cout<<"Questo Percorso ha troppe poche fermate!";
            return;
        }
        for(std::size_t i = 0; i<dim; i++)
        {
            cout<<"Inserisci l'orario di arrivo alla prossima fermata:";
            cin>>aminuti;
            cout<<"Inserisci l'orario di partenza dalla prossima fermata:";
            cin>>pminuti;
            orariFermate.emplace_back(orariPassaggi(Orario(aminuti), Orario(pminuti)));
        } 
        sistema.creaCorsa(std::move(codLinea), std::move(codPercorso), std::move(codCalendario), std::move(orariFermate));
    }catch(std::exception& e)
    {
        cout<<"Errore: "<<e.what()<<"\n";
        return;
    }
}
    

void InterfacciaSistema::inserisciFermataAPercorso(){

    if(!sistema.validaAmministratore())
    {
        cout<<"Permesso Negato! Metodo riservato ad un amministratore";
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
        std::cout<<"dimmi dove vuoi inserire la fermata:\n 1.in testa\n 2. in mezzo\n 3. alla fine";
        std::cin>>scelta;

        try{
            switch (scelta)
            {
            case 1:
                std::cout<<"inserisci il tempo necessario impiegato per passare dalla nuova fermata alla successiva";
                std::cin>>tSucc;
                numeroFermataPrecedente=0;
                sistema.aggiungiFermataAPercorso(codLinea,codPercorso,codFermata,numeroFermataPrecedente,0,tSucc);
                break;
            case 2:
                std::cout<<"inserisci la posizione della fermata precedente";
                std::cin>>numeroFermataPrecedente;

                std::cout<<"inserisci il tempo necessario per arrivare dalla fermata precedente alla nuova inserita";
                std::cin>>tPrec;

                std::cout<<"inserisci il tempo necessario impiegato per passare dalla nuova fermata alla successiva";
                std::cin>>tSucc;
                sistema.aggiungiFermataAPercorso(codLinea,codPercorso,codFermata,numeroFermataPrecedente,tPrec,tSucc);
                break;
            case 3:
                std::cout<<"inserisci il tempo necessario per arrivare dalla fermata precedente alla nuova inserita";
                std::cin>>tPrec;
                numeroFermataPrecedente=sistema.getNumeroFermateLinea(codLinea,codPercorso);
                sistema.aggiungiFermataAPercorso(codLinea,codPercorso,codFermata,numeroFermataPrecedente,tPrec,0);
                break;
            default:
                break;
            }
        }catch(std::exception& e){
            cout<<"ERRORE!"<< e.what()<<"\n";
        }
    }while(scelta >3||scelta <0);
        
}

    
