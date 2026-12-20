#ifndef CONTROLLER_RETE_H
#define CONTROLLER_RETE_H

#include <string>
#include<algorithm>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>
#include <unordered_map>
#include<map>
#include<memory>


#include "Fermata.h"
#include "RBTree.h"
#include "Linea.h"
#include "Calendario.h"
#include "Luogo.h"
#include "PercorsoLinea.h"
#include "Posizione.h"
#include "Orario.h"
#include "VisitatoreRete.h"
#include "VisitatoreGrafo.h"
#include "OsservatoreGrafo.h"
#include"ImportatoreGTFS.h"
#include "VisitatoreImportRete.h"

class ControllerRete
{
	// solo l'importatoreGTFS può usare i metodi definiti 
	friend class ImportatoreGTFS;
private:
	std::unordered_map<std::string, std::unique_ptr<Fermata>> fermate;
	std::unordered_map<std::string, std::unique_ptr<Calendario>> calendari;
	std::map<std::string, std::unique_ptr<Linea>> linee;
	int contatoreFermate;
	std::vector<OsservatoreRete*> osservatori;
	std::map<std::string, std::unique_ptr<Luogo>> luoghi;


	void creaFermataGTFS(const std::string& codiceFermata,const std::string& nome,const Posizione& posizione);
	void creaCorsaGTFS(const std::string& codiceLinea, const std::string& codicePercorso,const std::string& codiceCorsa, const std::string& codiceCalendario, const std::vector<orariPassaggi>&orariFermate);
	void creaLineaGTFS(const std::string& codice, const std::string& nome, TipoMezzo mezzo);
	void creaPercorsoLineaGTFS(const std::string& codiceLinea, const std::string& codicePercorso, const std::vector<std::string>& codiciFermate);
	void creaCalendarioGTFS(const std::string& codiceCalendario,const std::array<bool,7>& giorniAttivo, const Data& dataInizio, const Data& dataFine);
	void aggiungiEccezioneCalendarioGTFS(const std::string& codiceCalendario, const Data& data, bool attivo);
	//vede se il calendario o esiste
	bool checkCalendario(const std::string& codiceCalendario);
	//vede se la linea esiste
	bool checkLinea(const std::string& codiceLinea);

	std::vector<std::string> verificaImportazione() const
	{	
		VisitatoreImportRete vis;
		for (const auto& [codice, fermata] : fermate)
        fermata->accetta(vis);
		for (const auto& [codice, linea] : linee)
        linea->accetta(vis);
	}



	std::string creaCodiceFermata(const std::string& nome){
		std::string prefisso;
		for(unsigned char c: nome){
			if(std::isalpha(c)){
				prefisso += static_cast<char>(std::toupper(c));
				if (prefisso.size()==2)
					break;
			}
		}
		if(prefisso.size()<2){
			prefisso+='X';
		}
		std::string codice;

		//per evitare che ci siano duplicati

		do{
			codice=prefisso + std::to_string(++contatoreFermate);
		}while(fermate.find(codice)!= fermate.end());
		
		return codice;
	}
	void notifica()
	{	//faccio sapere agli iscritti che la rete è stata modificata
		for (OsservatoreRete* o : osservatori)
        o->reteModificata();
	}
	std::string minuscolo(std::string s)
	{
    	for (char& c : s)
        	c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    	return s;
	}

	void sostituisciRete(ControllerRete& reteNuova)
	{
		fermate.swap(reteNuova.fermate);
		calendari.swap(reteNuova.calendari);
		linee.swap(reteNuova.linee);
		std::swap(contatoreFermate, reteNuova.contatoreFermate);
		notifica();
	}

public:

	Fermata* cercaFermata(const std::string& codice)const;
	Calendario* cercaCalendario(const std::string & codice)const;
	Linea* cercaLinea(const std::string& codice)const;

	//crea e aggiunge la fermata, lancia eccezione 
	const std::string& creaFermata(const std::string& nome,const Posizione& posizione);
	const std::string& creaCorsa(const std::string& codiceLinea, const std::string& codicePercorso, const std::string& codiceCalendario, const std::vector<orariPassaggi>&orariFermate);

	const std::size_t& getNumeroFermate(const std::string& codLinea, const std::string& codPercorso) const;

	void inserisciFermataAPercorso(const std::string& codLinea, const std::string& codPercorso, const std::string& codFermata,int& numeroFermataPrecedente, int tPrec,int tSucc);

	std::shared_ptr<const GrafoRete> costruisciGrafo()const;

	void aggiungiOsservatore(OsservatoreRete* o);
	void rimuoviOsservatore(OsservatoreRete* o);

	const Posizione cercaLuogo(std::string& nomeLuogo);
	const std::vector<const Fermata*> cercaFermataNome(const std::string& nomeFermata)
	{
		std::string cercato = minuscolo(nomeFermata);
   		std::vector<const Fermata*> trovate;

    	for (const auto& [codice, fermata] : fermate){
			if (minuscolo(fermata->getNome()).find(cercato) != std::string::npos)
            	trovate.push_back(fermata.get());
		}        	

    return trovate;
	}


	

};
#endif
