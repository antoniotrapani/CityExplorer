#ifndef TRATTA_H
#define TRATTA_H

#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "Orario.h"
#include "Posizione.h"
#include"VisitatoreTratte.h"


class Tratta
{

public:
	//virtual List<Posizione> geometria();

	//	virtual List<Proprieta> proprieta();

	virtual const Orario& getOrarioInizio() const;
	virtual const Orario & getOrarioFine() const;
	virtual const Posizione& getPosizioneInizio()const;
	virtual const Posizione& getPosizioneFine()const;

	virtual const int  getDurata() const;
	// se non è tratta mezzo è tratta piedi
	virtual const bool verificaTrattaMezzo();
	virtual const int getDistanzaAPiedi() const;
	virtual const std::string getCodiceCorsa() const;
	virtual ~Tratta() =default;
	virtual std::string stampaTratta() const;

	virtual void accetta(VisitatoreTratte& v)const =0;



};
#endif
