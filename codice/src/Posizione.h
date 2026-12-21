#ifndef POSIZIONE_H
#define POSIZIONE_H

#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

class Posizione
{
private:
	double latitudine;

	double longitudine;

public:
	static constexpr int _VELOCITA_CAMMINATA= 100;//in metri al minuto
	Posizione();
	Posizione(double lat,double lon);
	double calcolaDistanza(const Posizione & pos);
	int distanzaMinuti(const Posizione& pos);
	const double getLatitudine()const;
	const double getLongitudine() const;
};
#endif
