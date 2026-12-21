#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "Itinerario.h"

Itinerario::Itinerario(Orario orarioPartenza,Orario orarioArrivo, int durata, int numeroCambi, int distanzaPiedi, std::vector<std::unique_ptr<Tratta>> tratte): orarioPartenza(orarioPartenza), orarioArrivo(orarioArrivo), durata(durata), numeroCambi(numeroCambi), distanzaPiedi(distanzaPiedi), tratte(std::move(tratte))
{}

std::string Itinerario::stampaItinerario()
{
	std::string msg = "PARTENZA: " + orarioPartenza.stampaOrario() + " DA: ";
	for(std::size_t i = 0; i<tratte.size()-1; i++)
	{
		msg = msg + tratte[i].get()->stampaTratta();
		msg = msg + "\n " + "------------------------------------------------------------------\n";
	}
	msg = msg + "SI ARRIVA: " + orarioArrivo.stampaOrario() + " A: " + tratte[tratte.size()-1].get()->stampaTratta();
	msg = msg + "\n " + "------------------------------------------------------------------\n";
	msg = msg + " IN TOTALE SI DOVRANNO FARE " + std::to_string(numeroCambi-1) + " CAMBI";
	msg = msg + "\n " + "------------------------------------------------------------------\n";
	msg = msg + " PERCORRENDO " + std::to_string(distanzaPiedi) + " METRI A PIEDI";
	msg = msg + "\n " + "------------------------------------------------------------------\n";
	msg = msg + " PER UN TOTALE DI " + std::to_string(durata) + " MINUTI";
	return msg;
}

const std::vector<std::unique_ptr<Tratta>>& Itinerario::getTratte()const{
	return tratte;
}


void Itinerario::accetta(VisitatoreTratte& v)const{
	for(const auto& tratta: tratte){
		tratta->accetta(v);
	}
}
