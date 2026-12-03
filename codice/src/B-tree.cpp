#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include<memory>
#include"Utente.h"
#include "Btree.h"

Btree::Btree(int t)
{
    Btree::radice->leaf = true; //non creo radice, la crea da sola appena nasce l'oggetto, imposto solo che è foglia
    if(t<4)
        throw std::invalid_argument("Il grado minimo di questo albero deve essere almeno 4");
}

Utente* cercaUtente(const std::string& email) //restituisce utente per due motivi, 1. se non trova posso restituire null, 2. se uso il riferimento devo fare eccezioni se non trovo 
{

}


