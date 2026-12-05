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
