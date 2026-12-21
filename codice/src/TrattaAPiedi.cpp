#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>
#include <iomanip>
#include <sstream>

#include "TrattaAPiedi.h"


TrattaAPiedi::TrattaAPiedi(const Orario & orarioInizio ,const Orario & orarioFine, const Posizione & partenza,const Posizione & arrivo,const int & distanza){

	TrattaAPiedi::orarioInizio=orarioInizio;
	TrattaAPiedi::orarioFine=orarioFine;
	TrattaAPiedi::partenza=partenza;
	TrattaAPiedi::arrivo=arrivo;
	TrattaAPiedi::distanza=distanza;
	
}

const Orario& TrattaAPiedi::getOrarioInizio() const{
	return orarioInizio;

}


const Orario& TrattaAPiedi::getOrarioFine() const{
	return orarioFine;

}

const Posizione& TrattaAPiedi::getPosizioneFine()const{
	return arrivo;
}

const Posizione& TrattaAPiedi::getPosizioneInizio()const{
	return partenza;
}

const int TrattaAPiedi::getDurata()const{
	return orarioFine-orarioInizio;
}

const int TrattaAPiedi::getDistanzaAPiedi()const{
	return distanza;
}

void TrattaAPiedi::accetta(VisitatoreTratte& v)const{
	v.visita(*this);
}

std::string TrattaAPiedi::stampaTratta() const {
	 std::ostringstream out;
    out << getOrarioInizio().stampaOrario() << " - " << getOrarioFine().stampaOrario()
        << "  A piedi, " << std::to_string(distanza) << " m"
        << " (" << (getOrarioFine() - getOrarioInizio()) << " min)";
    return out.str();
}
