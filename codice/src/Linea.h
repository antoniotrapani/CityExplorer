#ifndef LINEA_H
#define LINEA_H

#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "TipoMezzo.h"
#include "Array.h"
#include "PercorsoLinea.h"
#include "Fermata.h"
#include "Intervalli.h"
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
	const std::size_t& getNumeroFermate(const std::string& codPercorso) const;
	const std::string& creaCorsa(const std::string& codicePercorso, const Calendario* calendario, const std::vector<orariPassaggi>& orariFermate);
	void inserisciFermataAPercorso(const std::string& codicePercorso, Fermata * f,const int& numeroFermataPrecedente, int tPrec, int tSucc);
};
#endif
