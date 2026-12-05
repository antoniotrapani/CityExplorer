#ifndef B-TREE_H
#define B-TREE_H

#include<memory>
#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>
#include <UtenteRegistrato.h>


class Btree
{
    private:
        struct nodo {
            bool foglia; //true se è foglia, false altrimenti
            std::vector<std::string> chiavi;
            std::vector<std::unique_ptr<nodo>> figli;
            std::vector<std::unique_ptr<UtenteRegistrato>> valori;
        };
        int gradoMinimo;
        std::unique_ptr<nodo> radice;
        bool inserisciUtente(std::unique_ptr<UtenteRegistrato> ut, std::string email);

    public:
        Btree(int t);
        std::size_t ricercaBinaria(const nodo* tmp, const std::string& email) const ;
        UtenteRegistrato* cercaUtente(const std::string& email); 
        void dividiFiglio(nodo* daDividere, std::size_t dim);
        void inserisciNonPieno(nodo* nd, std::string email, std::unique_ptr<UtenteRegistrato> ut);
    
};
#endif
