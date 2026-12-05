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
	Posizione(double lat,double lon);
};
#endif
