#ifndef ORARIO_H
#define ORARIO_H

#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>
#include <iomanip>
#include <sstream>

#include"Eccezioni.h"

// i minuti da mezzanotte possono sforare le 24 ore e anche essere negative, il problema è soltanto della visualizzazione
class Orario
{
private:
	int minutiDaMezzanotte;

public:
	Orario() = default;
	Orario(int min);
	Orario(const std::string & orario);
	int getMinuti()const{return minutiDaMezzanotte;};
	int operator-(const Orario& altro)const;
	int operator+(const Orario& altro)const;
	bool operator<(const Orario& altro)const;
	bool operator<=(const Orario& altro)const;
	bool operator>(const Orario& altro)const;
	bool operator>=(const Orario& altro)const;
	std::string stampaOrario()const;
};

struct orariPassaggi
{
	Orario aOrario; //arrivo alla fermata
	Orario pOrario; //partenza dalla fermata
};


#endif
