#ifndef GRAFO_RETE_H
#define GRAFO_RETE_H

#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>
#include<unordered_map>

#include "Fermata.h"
#include "Posizione.h"
#include "Orario.h"
#include "Corsa.h"


//connessione mezzo, per ogni passaggio di ogni corsa c'è una connessione
struct ConnessioneMezzo{
	std::size_t indiceFermataOrigine;
	std::size_t indiceFermataDestinazione;
	Orario oOrigine;
	Orario oDestinazione;
	std::size_t indiceCorsa; //corsa di cui fanno parte le fermate
};

struct ConnessionePiedi{
	std::size_t indiceFermataDestinazione;
	int minutiConnessione;
	double distanzaPiedi;// la distanza è in metri
};


class GrafoRete
{
private:
	std::vector<infoCorsa> corse; //vettore che ci da le info delle corse
	std::unordered_map<std::string, std::size_t> indiciFermate; //converto codice fermata in un indice
	std::vector<infoFermata> fermate; //qui invece acceddo alle info delle fermate dall'indice
	std::vector<ConnessioneMezzo> conMezzi; //elenca tutti i tratti percorsi dai mezzi in tutta la rete, ordinato per orario partenza
	std::vector<std::vector<ConnessionePiedi>> conPiedi;//una riga per ognifermata, elenca le fermate raggiungibili a piedi da partenza
	static constexpr double _DISTANZA_MAX_PIEDI = 700; //in metri
	void ordinaConnessioniMezzi(){
		if(conMezzi.empty())
			return;
		//normalmente abbiamo valore massimo 1440, siccome abbiamo presupposto possa superare la mezzanotte, lo cerchiamo per sicurezza
		int max = 0;
		for(std::size_t i = 0; i<conMezzi.size(); i++)
		{
			if(conMezzi[i].oOrigine.getMinuti() > max)
				max = conMezzi[i].oOrigine.getMinuti();
		}
		
		std::vector<std::size_t> conteggio(max + 1, 0);
    	for (const ConnessioneMezzo& c : conMezzi)
        	++conteggio[c.oOrigine.getMinuti()];

		for (int m = 1; m <= max; ++m)
        conteggio[m] += conteggio[m - 1];

		std::vector<ConnessioneMezzo> ordinate(conMezzi.size());
    	for (std::size_t i = conMezzi.size(); i > 0; i--)
    	{
        	int m = conMezzi[i].oOrigine.getMinuti();
        	ordinate[--conteggio[m]] = conMezzi[i];
    	}
    	conMezzi = std::move(ordinate);
		}//counting sort sul vettore di connessioneMezzo, è molto efficiente obv, ho solo 1440 minuti (circa)
	
		
	void calcolaConnessioniPiedi(){
		// per ogni fermata scorro tutte le fermate non visitate, mi calcolo la distanza e creo le connessioni se vanno bene
		for(std::size_t i=0;i<fermate.size();i++){
			for(std::size_t j=i+1;j<fermate.size();j++){
				double dist= fermate[i].pos.calcolaDistanza(fermate[j].pos);
				if(dist<=_DISTANZA_MAX_PIEDI){
					//per metterlo in conPiedi calcolo i minuti 
					int minuti= fermate[i].pos.distanzaMinuti(fermate[j].pos);
					conPiedi[j].push_back(ConnessionePiedi{i,minuti,dist});
					conPiedi[i].push_back(ConnessionePiedi{j,minuti,dist});
				}
			}
		}
	}
	
	

public:
	GrafoRete(std::unordered_map<std::string, std::size_t> indiciFermate, std::vector<infoFermata> fermate, std::vector<infoCorsa> corse, std::vector<ConnessioneMezzo> conMezzi);
	std::size_t getNumeroFermate() const { return fermate.size(); }
    std::size_t getNumeroCorse() const { return corse.size(); }
	const std::vector<ConnessioneMezzo>& getConnessioniMezzi() const { return conMezzi; }
    const std::vector<ConnessionePiedi>& getConnessioniPiedi(std::size_t s) const { return conPiedi[s]; }
	const infoFermata& getFermata(std::size_t i) const { return fermate[i]; }
    const infoCorsa& getCorsa(std::size_t i) const { return corse[i]; }
};

#endif
