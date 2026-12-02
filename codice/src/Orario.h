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
	int getMinuti()const{return minutiDaMezzanotte;};
	int operator-(const Orario& altro)const;
};
#endif
