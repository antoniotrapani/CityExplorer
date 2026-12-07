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

	void stampaMenuOspite(){
		std::cout<<"scegli una delle opzioni: \n 1. CreaRichiesta per cercare il migliore itinerario \n 2. VisualizzaLinee per vedere tutte le tratte dei mezzi \n 3. Visualizza per orario per vedere tutte le tratte in base all'ora di partenza \n 4. EsportaItinerario per esportare uno degli itinerari tra i preferiti o la cronologia \n";
	}
	void stampaMenuRegistrato(){

	std::cout<<"scegli una delle opzioni: \n 1. CreaRichiesta per cercare il migliore itinerario \n 2. VisualizzaLinee per vedere tutte le tratte dei mezzi \n 3. Visualizza per orario per vedere tutte le tratte in base all'ora di partenza \n 4. EsportaItinerario per esportare uno degli itinerari tra i preferiti o la cronologia \n 5. SalvaPreferito per salvare l'ulitmo itinerario nei preferiti\n 6. Seleziona un itinerario da ripercorrere tra i preferiti o la cronologia \n";
	}
	void stampaMenuAmministratore(){
		std::cout<<"scegli una delle opzioni: \n 1. CreaRichiesta per cercare il migliore itinerario \n 2. VisualizzaLinee per vedere tutte le tratte dei mezzi \n 3. Visualizza per orario per vedere tutte le tratte in base all'ora di partenza \n 4. EsportaItinerario per esportare uno degli itinerari tra i preferiti o la cronologia \n 5. SalvaPreferito per salvare l'ulitmo itinerario nei preferiti\n 6. Seleziona un itinerario da ripercorrere tra i preferiti o la cronologia \n 7. AggiungiFermata \n 8. AggiungiCorsa \n 9. AggiungiLinea \n 10. RimuoviFermata \n 11. Rimuovi corsa";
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

	//TODO: funzione per uscire dall'account; devi cambiare utente in un utente ospite
};
#endif
