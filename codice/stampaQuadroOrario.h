#ifndef STAMPA_QUADRO_ORARIO_H
#define STAMPA_QUADRO_ORARIO_H

#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "String.h"
#include "Array.h"
#include "Tabella.h"
#include "Colonna.h"
#include "Linea.h"
#include "PercorsoLinea.h"
#include "Corsa.h"
#include "Passaggio.h"

class stampaQuadroOrario
{
private:
	String -direzione;

	String -intestazione;

	Array<Tabella> tabelle;

	Colonna -colonnaCorrente;


public:
	void StampaQuadroOrario(String direzione);

	bool visita(Linea l);

	bool visita(PercorsoLinea p);

	bool visita(Corsa c);

	bool visita(Passaggio pa);

	String risultato();

};
#endif
