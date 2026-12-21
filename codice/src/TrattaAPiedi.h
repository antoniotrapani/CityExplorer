#ifndef TRATTA_A_PIEDI_H
#define TRATTA_A_PIEDI_H

#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "Orario.h"
#include "Posizione.h"
#include "Tratta.h"



class TrattaAPiedi: public Tratta
{
private:
	Orario orarioInizio;
	Orario orarioFine;
	Posizione partenza;
	Posizione arrivo;
	int distanza;


public:
	TrattaAPiedi(const Orario & orarioInizio ,const Orario & orarioFine, const Posizione & partenza,const Posizione & arrivo,const int & distanza);

	//List<Posizione> geometria();

	//List<Proprieta> proprieta();

	const int getDurata() const;
	const Orario& getOrarioInizio() const;
	const Orario & getOrarioFine() const;
	const int getDistanzaAPiedi()const override;
	const std::string getCodiceCorsa() const override{return nullptr;};
	const bool verificaTrattaMezzo() override{return false;};
	std::string stampaTratta() const override;
	const Posizione& TrattaAPiedi::getPosizioneFine()const;
	const Posizione& TrattaAPiedi::getPosizioneInizio()const;
	void accetta(VisitatoreTratte& v)const override;
};
#endif
