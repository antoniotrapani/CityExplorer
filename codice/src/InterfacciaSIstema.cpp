#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "InterfacciaSIstema.h"
#include "VisitatoreLinee.h"
#include "CityExplorer.h"

void InterfacciaSIstema::visitaLinee()
{
    VisitatoreLinee v= VisitatoreLinee();
    CityExplorer& sistema= CityExplorer::getInstance();
    sistema.visita(v);
}

void InterfacciaSIstema::visualizzaPerOrario(std::string codiceLinea, std::string direzione)
{
}
