#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "Planner.h"

using namespace std;

struct FermataArricchita{
	int indice;
	int distanza;
};

vector<unique_ptr<Tratta>>  Planner::creaTratte(const Posizione & partenza,const Posizione & arrivo,const  Orario & orarioPartenza,const CriterioOttimizzazione&  criterio,const  int distanzaMaxPiedi)
{
	vector<FermataArricchita>  fermate_origini = grafo.calcolaFermateVicine(partenza,distanzaMaxPiedi);

	//calcola fermate vicine della partenza e destinazione

	//scansiona connessioni

	//ricostruisci

	//creo uno stack

}

void  Planner::invalidaGrafo()
{
}

void  Planner::scansionaConnessioni(List<Fermata> origini, List<Fermata> destinazioni)
{
}

Stack<Tratta>  Planner::ricostruisciPercorso()
{
	return 0;
}
