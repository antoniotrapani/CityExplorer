#ifndef B-TREE_H
#define B-TREE_H

#include<memory>
#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>
#include <Utente.h>


class Btree
{
    private:
        struct nodo {
            bool leaf; //true se è foglia, false altrimenti
            std::vector<std::string> chiavi;
            std::vector<std::unique_ptr<nodo>> figli;
            std::vector<std::unique_ptr<Utente>> valori;
        };
        int gradoMinimo;
        std::unique_ptr<nodo> radice;

    public:
        Btree(int t);
        Utente* cercaUtente(const std::string& email); 

    
};
#endif
