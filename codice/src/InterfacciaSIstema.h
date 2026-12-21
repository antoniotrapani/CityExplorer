#ifndef INTERFACCIA_SISTEMA_H
#define INTERFACCIA_SISTEMA_H

#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include"CityExplorer.h"


class InterfacciaSistema
{
private:
	CityExplorer& sistema;

	/*
	Metodi di stampa dei menu, da curare
	void stampaMenuOspite(){
		std::cout<<"scegli una delle opzioni: \n 1. CreaRichiesta per cercare il migliore itinerario \n 2. VisualizzaLinee per vedere tutte le tratte dei mezzi \n 3. Visualizza per orario per vedere tutte le tratte in base all'ora di partenza \n 4. EsportaItinerario per esportare uno degli itinerari tra i preferiti o la cronologia \n";
	}
	void stampaMenuRegistrato(){

	std::cout<<"scegli una delle opzioni: \n 1. CreaRichiesta per cercare il migliore itinerario \n 2. VisualizzaLinee per vedere tutte le tratte dei mezzi \n 3. Visualizza per orario per vedere tutte le tratte in base all'ora di partenza \n 4. EsportaItinerario per esportare uno degli itinerari tra i preferiti o la cronologia \n 5. SalvaPreferito per salvare l'ulitmo itinerario nei preferiti\n 6. Seleziona un itinerario da ripercorrere tra i preferiti o la cronologia \n";
	}
	void stampaMenuAmministratore(){
		std::cout<<"scegli una delle opzioni: \n 1. CreaRichiesta per cercare il migliore itinerario \n 2. VisualizzaLinee per vedere tutte le tratte dei mezzi \n 3. Visualizza per orario per vedere tutte le tratte in base all'ora di partenza \n 4. EsportaItinerario per esportare uno degli itinerari tra i preferiti o la cronologia \n 5. SalvaPreferito per salvare l'ulitmo itinerario nei preferiti\n 6. Seleziona un itinerario da ripercorrere tra i preferiti o la cronologia \n 7. AggiungiFermata \n 8. AggiungiCorsa \n 9. AggiungiLinea \n 10. RimuoviFermata \n 11. Rimuovi corsa";
	}
	*/
	
	const Posizione chiediPosizione(const std::string& msg){
	int sceltaPosizione = 0;
    bool ok = false;
    std::string  nomeLuogo;
    std::string nomeFermata;
    std::vector<const Fermata*> ris;
    do{
        std::cout<<msg;
        std::cout<<"Luogo noto o da una fermata? Ne conosci il nome o hai delle coordinate precise?\n\t1. Luogo noto (per nome);\n\t2. Fermata (per nome);\n\t3. Ho delle coordinate (lat, long).";
        switch(sceltaPosizione)
            {
                case 1: 
                    std::getline(std::cin, nomeLuogo);
                    try{
                        
                        return sistema.cercaLuogo(nomeLuogo);
                    } catch(std::exception& e)
                    {
                        std::cout<<"Spiacenti, questo luogo non è ancora stato inserito nel sistema, prova ad inserire qualche luogo vicino; in alternativa le sue coordinate andranno bene";
                        continue;
                    }
			case 2:
				//to do stampa linee e fermate di ogni linea prima di questo
                std::getline(std::cin, nomeFermata);
                ris =  sistema.cercaFermataNome(nomeFermata);
                if(ris.empty())
                {
                    std::cout<<"Spiacenti, il nome di questa fermata non corrisponde ad alcuna fermata inserita nel sistema. Prova ad inserire qualche luogo vicino; in alternativa le sue coordinate andranno bene";
                    continue;
                }
                std::cout<<"Le seguenti fermate corrispondono al nome che hai digitato:\n\n";
                std::size_t scelta = 0;
                for(std::size_t i = 0; i<ris.size(); i++)
                {
                    std::cout<<"\t"<<i<<" "<<ris[i]->getCodice()<<ris[i]->getNome();
                }
                std::cout<<"Digita l'indice corrispondente al nome completo della fermata da cui partire";
                std::cin>>scelta;
                return ris[scelta]->getPosizione();
            case 3:
                double lat = 0.0;
                double log = 0.0;
                std::cout<<"Inserisci la latitudine: \n";
                std::cin>>lat;
                std::cout<<"Inserisci la longitudine: \n";
                std::cin>>log;
                Posizione p = Posizione(lat, log);
                return p;
        }
    }while(!ok);

	}
public:

	InterfacciaSistema();
	void visitaLinee();
	void visualizzaPerOrario(std::string codiceLinea, std::string direzione);
	void registrazione();
	void accesso();
	void stampaMenu();
	void creaFermata();
	void creaCorsa();
	void inserisciFermataAPercorso();
	void creaItinerario();
    void importaRete();
    

	//TODO: funzione per uscire dall'account; devi cambiare utente in un utente ospite
};
#endif
