#ifndef LETTORE_C_S_V_H
#define LETTORE_C_S_V_H

#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>


class LettoreCSV
{
public:
	void LettoreCSV(std::string percorsoFile);

	bool prossimaRiga();

	std::string campo(std::string colonna);

	bool haColonna(std::string colonna);

};
#endif
