#ifndef B_TREE_H
#define B_TREE_H

#include<memory>
#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>
#include "Eccezioni.h"


template <typename K, typename V> class Btree
{
    private:
        struct nodo {
            nodo(bool f = true) : foglia(f) {};//costruttore di nodo
            bool foglia; //true se è foglia, false altrimenti
            std::vector<std::string> chiavi;
            std::vector<std::unique_ptr<nodo>> figli;
            std::vector<std::unique_ptr<V>> valori;
        };
        int gradoMinimo;
        std::unique_ptr<nodo> radice;
        
        void dividiFiglio(nodo* daDividere, std::size_t dim);
        void inserisciNonPieno(nodo* nd, std::string email, std::unique_ptr<UtenteRegistrato> ut);
        std::size_t ricercaBinaria(const nodo* tmp, const std::string& email) const ;
        
    public:
        
        Btree(int t)
        {
            if(t<4)
                throw std::invalid_argument("Il grado minimo di questo albero deve essere almeno 4");
        
            radice= std::make_unique<nodo>(true); //non creo radice, la crea da sola appena nasce l'oggetto, imposto solo che è foglia
        }

        //implemento la ricerca binaria
        std::size_t ricercaBinaria(const nodo* tmp, const std::string& email) const 
        {
            std::size_t n = tmp->chiavi.size();
            std::size_t i = 0;
            while(i<n)
            {
                std::size_t m = (i+n) / 2;
                if(email <= tmp->chiavi[m])
                    n = m;
                else
                    i = m+1;
            }
            return i;
        }

        V* cerca(const std::string& email) //restituisce utente per due motivi, 1. se non trova posso restituire null, 2. se uso il riferimento devo fare eccezioni se non trovo 
        {
            nodo* tmp = radice.get(); //prima di tutto, prendo la radice
            while(tmp)
            {
                std::size_t pos = ricercaBinaria(tmp, email);
                if(pos < tmp->chiavi.size() && email == tmp->chiavi[pos]) //se la binary search mi torna un indice
                    return (tmp->valori[pos].get()); //a me basta verificare che in pos ci sia la chiave, perché sicuramente non è dopo (gli altri sono > e manco prima)
                if(tmp->foglia)
                    return nullptr;
                tmp = tmp->figli[pos].get(); //posso tranquillamente accedere direttamente al pos-esimo figlio, data la 
                //prop del btree tale per cui le chiavi nei figli vanno ad intervalli, sicuramente non devo checkare quelli prima
            }
            return nullptr;
        }

        bool inserisci(std::unique_ptr<V> valore, std::string chiave) //unico metodo esposto all'esterno
        {
            //per prima cosa cerchiamo la chiave, se c'è già non inseriamo
            UtenteRegistrato* tmp = cercaUtente(email);
            if(tmp)
                return false; //l'utente c'era già
            
            //se la radice è piena la dobbiamo dividere
            if(radice->chiavi.size() == 2*gradoMinimo - 1)
            {
                std::unique_ptr<nodo> nRad = std::make_unique<nodo>(false); //creo una nuova radice
                nRad->figli.push_back(std::move(radice)); //metto la radice come figlio della nuova, passo proprietà della radice al vettore figli di Nrad, dopo che l'ho inserita
                radice = std::move(nRad); //imposto la radice a nRad, ora radice contiene Nrad, il suo vecchio contenuto è passato al vettore di figli
                //il move mi serve per fare assegnazione di un unique ptr
                dividiFiglio(radice.get(), 0); //ora ho diviso
                
            }
            //chiamo con move di utenti perché è uno uniqueptr, posso chiamare con move di email e uso una copia in meno
            inserisciNonPieno(radice.get(), std::move(email), std::move(ut));
            
        }


        void dividiFiglio(nodo* daDividere, std::size_t posizione)
        {
            nodo* pieno = daDividere->figli[posizione].get(); //mi prendo il nodo pieno
            bool foglia = pieno->foglia; //controllo se è foglia
            std::unique_ptr<nodo> fratello = std::make_unique<nodo>(foglia); //creo un fratello, deve essere allo stesso livello, se è foglia lui lo sarà anche il fratello

            //ora sposto le ultime t-1 chiavi nel fratello (tutte quelle dopo la mediana, che si trova in pos t-1)
            //in pieno rimangono le prima t chiavi (dove t = gradoMinimo)
            for(std::size_t i = gradoMinimo; i<pieno->chiavi.size(); i++)
            {   
                //sposto i-esimo chiave in fratello
                fratello->chiavi.push_back(std::move(pieno->chiavi[i]));
                //sposto i-esimo valore in fratello
                fratello->valori.push_back(std::move(pieno->valori[i]));
            }
            //se pieno non è una foglia, sposto anche gli ultimi t-1 figli nel fratello
            if(!foglia)
            {
                for(std::size_t i = gradoMinimo; i < pieno->figli.size(); i++)
                    fratello->figli.push_back(std::move(pieno->figli[i]));
            }
            //ora trovo chiave e valore mediano per metterli nel padre
            //move per le chiavi è per ottimizzare, per gli utenti ovviamente serve
            std::string chiaveMediana = std::move(pieno->chiavi[gradoMinimo - 1]);
            std::unique_ptr<V> valMediano = std::move(pieno->valori[gradoMinimo -1]);

            pieno->chiavi.resize(gradoMinimo -1);
            pieno->valori.resize(gradoMinimo -1);
            if(!foglia) //figlio ne rimane uno in più perché non lo abbiamo salito
                pieno->figli.resize(gradoMinimo);
            
            //sposto chiavemediana, valoremediano e il nuovo figlio
            daDividere->chiavi.insert(daDividere->chiavi.begin() + posizione, std::move(chiaveMediana));
            daDividere->valori.insert(daDividere->valori.begin() + posizione, std::move(valMediano));
            //daDividere->figli.insert(daDividere->figli.begin() + posizione-1, std::move(fratello));
            //TODO: da rivedere la questione se +1 o -1
            daDividere->figli.insert(daDividere->figli.begin() + posizione+1, std::move(fratello));
        }


        void inserisciNonPieno(nodo* nd, std::string chiave, std::unique_ptr<V> valore)
        {
            for(;;)
            {
                std::size_t posizione = ricercaBinaria(nd, email);
                if(nd->foglia) //tutto ok, inserisco
                {
                    nd->chiavi.insert(nd->chiavi.begin() + posizione, std::move(chiave));
                    nd->valori.insert(nd->valori.begin() + posizione, std::move(valore));
                    return;
                }
                //l'idea è che divido mentre scendo, se dove devo inserire è pieno lo divido
                if(nd->figli[posizione]->chiavi.size() == 2 * gradoMinimo -1)
                {
                    dividiFiglio(nd, posizione); //ovviamente chiamo il dividi sul padre ma a essere diviso è il figlio
                    if(email > nd->chiavi[posizione]) //capisco in quale figlio è giusto scendere
                        posizione++; //se è meta dx incremento posizione
                }
                //scendo
                nd = nd->figli[posizione].get();
            }
        }

        
    
};
#endif
