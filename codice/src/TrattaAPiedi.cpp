#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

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

const int TrattaAPiedi::getDurata()const{
	return orarioFine-orarioInizio;
}

const int TrattaAPiedi::getDistanzaAPiedi()const{
	return distanza;
}



List<Posizione> TrattaAPiedi::geometria()
{
	return 0;
}

List<Proprieta> TrattaAPiedi::proprieta()
{
	return 0;
}
