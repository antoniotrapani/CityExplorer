#ifndef LINEA_H
#define LINEA_H

#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "TipoMezzo.h"
#include "PercorsoLinea.h"
#include "Fermata.h"
#include "Calendario.h"
#include "Orario.h"
#include "VisitatoreRete.h"
#include<memory>
class Linea
{
private:
	std::string codice;
	std::string nome;
	TipoMezzo tipoMezzo;
	std::vector<std::unique_ptr<PercorsoLinea>> percorsi;



public:
	void accetta(VisitatoreRete& v) const;
	const std::size_t& getNumeroFermate(const std::string& codPercorso) const;
	const std::string& creaCorsa(const std::string& codicePercorso, const Calendario* calendario, const std::vector<orariPassaggi>& orariFermate);
	void inserisciFermataAPercorso(const std::string& codicePercorso, Fermata * f,const int& numeroFermataPrecedente, int tPrec, int tSucc);
	const std::string& getCodice()const;
	const TipoMezzo& getTipoMezzo() const;
	const PercorsoLinea* cercaPercorso(const std::string& codicePercorso) const;


	PercorsoLinea* cercaPercorso(const std::string& codicePercorso) const;

	//aggiunge un percorso alla linea se non c'è già
	void creaPercorso(const std::string& codicePercorso,const std::vector<Fermata*> vettoreFermate );
};
#endif
