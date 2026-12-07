#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "GrafoRete.h"


GrafoRete::GrafoRete(std::unordered_map<std::string, std::size_t> indiciFermate, std::vector<infoFermata> fermate, std::vector<infoCorsa> corse, std::vector<ConnessioneMezzo> conMezzi, double distanzaMaxPiedi)
{
	GrafoRete::corse = corse;
	GrafoRete::indiciFermate = indiciFermate;
	GrafoRete::fermate = fermate;
	GrafoRete::conMezzi = conMezzi;
	GrafoRete::conPiedi = conPiedi;
	ordinaConnessioniMezzi();
	calcolaConnessioniPiedi(distanzaMaxPiedi);
}