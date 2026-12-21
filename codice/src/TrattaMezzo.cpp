#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>
#include <sstream>


#include "TrattaMezzo.h"


const Orario& TrattaMezzo::getOrarioInizio() const{
	return orarioInizio;

}


const Orario& TrattaMezzo::getOrarioFine() const{
	return orarioFine;

}

const Posizione & TrattaMezzo::getPosizioneFine()const{
	return fermataDiscesa.pos;
}

const Posizione& TrattaMezzo::getPosizioneInizio()const{
	return fermataSalita.pos;
}

void TrattaMezzo::accetta(VisitatoreTratte& v)const{
	v.visita(*this);
}

std::string TrattaMezzo::stampaTratta() const{
	infoCorsa c = getCorsa();
	infoFermata f1 = getFermataSalita();
	infoFermata f2 = getFermataDiscesa();

	std::ostringstream out;
    out << getOrarioInizio().stampaOrario() << " - " << getOrarioFine().stampaOrario()
        << "  " << std::to_string(c.tipoMezzo) << " " << c.codiceCorsa
        << " direzione " << c.direzione
        << ": da " << f1.nomeFermata << " a " << f2.nomeFermata;
    return out.str();
}


/*
List<Posizione> TrattaMezzo::geometria()
{
	return 0;
}

List<Proprieta> TrattaMezzo::proprieta()
{
	return 0;
}
*/