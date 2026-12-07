#ifndef ORARIO_H
#define ORARIO_H

#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

class Orario
{
private:
	int minutiDaMezzanotte;

public:
	Orario(int min);
	int getMinuti()const{return minutiDaMezzanotte;};
	int operator-(const Orario& altro)const;
};

struct orariPassaggi
{
	Orario aOrario; //arrivo alla fermata
	Orario pOrario; //partenza dalla fermata
};


#endif
