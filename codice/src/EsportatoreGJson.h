#ifndef ESPORTATORE_G_JSON_H
#define ESPORTATORE_G_JSON_H

#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "Itinerario.h"
#include"include/json.hpp"
#include"Posizione.h"
#include "VisitatoreTratte.h"

class EsportatoreGJson: public VisitatoreTratte
{
private:
	Posizione posIniziale;
	Posizione posFinale;
	bool isPrimaTratta=true;
	nlohmann::json features;//tipo definito nel file hpp come una collezione di features

	//voglio le coordinate in formato longitudine latitudine
	static nlohmann::json coordinate(const  Posizione &p);

	static nlohmann::json linea(const Posizione& inizio, const Posizione & fine);
	static nlohmann::json punto(const Posizione & p,const std::string& nome,const std::string& colore );
	void registraEstremi(const Posizione& inizio, const Posizione & fine);


public:
	std::string esporta(const Itinerario& it);
	void visita(const TrattaMezzo& t)override;
	void visita(const TrattaAPiedi& t)override;

};
#endif
