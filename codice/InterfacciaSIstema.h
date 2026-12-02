#ifndef INTERFACCIA_S_ISTEMA_H
#define INTERFACCIA_S_ISTEMA_H

#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "String.h"

class InterfacciaSIstema
{
public:
	void visitaLinee();

	void visualizzaPerOrario(String codiceLinea, String direzione);

};
#endif
