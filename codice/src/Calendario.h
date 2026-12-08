#ifndef CALENDARIO_H
#define CALENDARIO_H

#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>
#include<array>
#include<map>

#include "Data.h"
#include "Eccezioni.h"

//nel GTFS ci sono eccezioni che sono 1 se la corsa viene aggiunta in quel giorno oppure 2 se la corsa è rimossa in quel giorno
enum class TipoEccezione{aggiunto,rimosso};
class Calendario
{
private:
	std::string codice;


	Data dataInizio;

	std::array<bool,7> giorniAttivo;

	Data dataFine;

	//RB-tree ordinato per capire se ci sono giorni diversi dalla normalità
	std::map<Data,TipoEccezione> giorniEccezioni;


public:
	//void attivoIl(Date d);
	Calendario(std::string codice, Data inizio,Data fine,std::array<bool,7> giorniAttivi);

	//mi dice se è attivo in un giorno qualsiasi
	bool verificaAttivoData(const Data& d)const;

	void aggiungiEccezione(const Data& d, TipoEccezione tipo);
	void rimuoviEccezione(const Data& d);

	const std::string& getCodice()const;
	const Data& getDataInizio()const;
	const Data& getDataFine()const;

	//mi dice se è attivo un giorno della settimana generico
	bool attivoIl(GiornoSettimana g)const;

};
#endif
