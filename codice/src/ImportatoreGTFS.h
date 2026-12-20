#ifndef IMPORTATOREG_T_F_S_H
#define IMPORTATOREG_T_F_S_H

#include<vector>
#include<unordered_map>
#include<unordered_set>
#include<fstream>
#include "ControllerRete.h"
#include "Data.h"
#include "Posizione.h"
#include "LettoreFileGTFS.h"
#include "Algoritmi.h"
#include "Orario.h"
#include "LettoreCalendario.h"
#include "LettoreCorse.h"
#include "LettoreFermate.h"
#include "LettoreLinee.h"
#include "LettorePassaggi.h"
#include "LettoreEccezioniCalendario.h"

struct infoImportazione{
    std::size_t numCalendari = 0;
    std::size_t numFermate = 0;
    std::size_t numLinee = 0;
    std::size_t numPercorsi = 0;
    std::size_t numCorse = 0;
    std::size_t numCorseScartate = 0;
    std::vector<std::string> avvisi;
};
class ImportatoreGTFS
{
    public:
        explicit ImportatoreGTFS(ControllerRete& reteSistema);
        infoImportazione importaRete(const std::string& pathCartella);
        //tutti i metodi che abbiamo scritto per i lettori
        void calendarioLetto(const std::string& codice, const std::array<bool, 7>& giorni, const Data& inizio, const Data& fine);
        void corsaLetta(const std::string& codiceCorsa, const std::string& codiceLinea,const std::string& codiceCalendario, const std::string& direzione);
        void lineaLetta(const std::string& codice, const std::string& nome, TipoMezzo mezzo);
        //deve controllare la coerenza degli orari se parte prima di arrivare allora scarto la riga o anche se una fermata del passaggio non esiste
        void passaggioLetto(const std::string& codiceCorsa, int sequenza, const std::string& codiceFermata, Orario arrivo, Orario partenza);
        void fermataLetta(const std::string& codice, const std::string& nome, const Posizione& pos);
        void eccezioneLetta(const std::string& codiceCalendario, const Data& data, bool attivo);

        //questo mette la corsa tra quelle scartate cioé se lettore passaggi scarta anche una sola riga(una corsa con non tutti i passaggi non è buona)
        void passaggioScartato(const std::string& codiceCorsa);
        
        infoImportazione importa(const std::string& nomeCartella);


    private:
        ControllerRete& reteReale;
        ControllerRete* reteTmp; //rete creata durante l'importazione, se l'importazione va bene sostituisci la rete
        //reale con quella temporanea, se va male teniamo quella reale e questa va a null
        infoImportazione info;

        struct DatiCorsa{
            std::string codiceLinea;
            std::string codiceCalendario;
            std::string direzione;
        };

        struct DatiPassaggio{
            int sequenza;
            std::string codiceFermata;
            Orario arrivo;
            Orario partenza;
        };
        //strutture tmp che usiamo per l'importazione
        std::unordered_map<std::string, DatiCorsa> corse; //codice corsa -> dati della corsa
        std::unordered_map<std::string, std::vector<DatiPassaggio>> passaggi; //codice corsa -> dati passaggi
        std::unordered_set<std::string> corseProblematiche; //corse con passaggi che abbiamo scartato
        //per ogni linea, codice linea -> mappa che associa sequenza di fermate con codice percorsoLinea associato ad esse
        //cioè, linea -> sequenza codici fermate -> codice percorso, perché un percorso linea è identificato 
        std::unordered_map<std::string, std::map<std::vector<std::string>, std::string>> percorsi;

        //funzione che uso per chiamare l'alg di sorting col minore
        const bool confrontaMinorePassaggi (const DatiPassaggio& a,const DatiPassaggio& b)
        {  
            return a.sequenza<b.sequenza;
        }

        const bool confrontaMinoreStringhe(const std::string& a, const std::string& b)
        {
             return a<b;
        }

        void creaCorse(){
            //mi serve un vettore sempre ordinato nello stesso modo (fra diverse importazioni) di corse
            //l'idea è che i percorsi a cui le corse appartengono vengano creati a partire da queste ultime
            //a questo punto, io vedo la corsa c1 e creo percorso associato (linea1_p1), alla prossima importazione
            //vorrei che il codice linea1_p1 sia associato allo stesso percorso a cui era associato prima
            //sicche i percorsi li scorro e li vedo in ordine di come scorro le corse, voglio le corse ordinate
            //quindi creo un vettore di appoggio coi codici delle corse e li ordino alfabeticamente
            std::vector<std::string> codici;
            codici.reserve(corse.size());
            for(const auto & [codice,dati]: corse){
                codici.push_back(codice); //prendo i codici corsa
            }
            //sorting delle corse
            //che ordinamento conviene? è un vettore di stringhe
            algoritmi::randomizedQuickSort(codici,confrontaMinoreStringhe);


            //faccio tutti i controlli con altri file
            //prima di cercare il percorso linea devo vedere se la corsa è problematica oppure se ci siano almeno 2 passaggi oppure se fanno riferimento a calendari o linee inesistenti
            for(const std::string& c : codici){
                //vedo se la corsa ha un passaggio scartato (quindi è dentro corseProblematiche)
                if(corseProblematiche.find(c)!=corseProblematiche.end()){
                    info.numCorseScartate++;
                    info.avvisi.push_back("eliminata la fermata con codice "+c+ "aveva almeno un passaggio non valido\n");
                    continue;
                }

                //vedo se ha almeno due passaggi
                auto it = passaggi.find(c);
                if(it==passaggi.end()||it->second.size()<2){
                    info.numCorseScartate++;
                    info.avvisi.push_back("scartata la corsa con codice "+c+ " aveva meno di due passaggi");
                    continue;
                }

                //vedo se ha calendario o linea
                const DatiCorsa& corsa = corse.at(c);
                if(!(reteTmp->checkCalendario(corsa.codiceCalendario))||!(reteTmp->checkLinea(corsa.codiceLinea))){
                    info.numCorseScartate++;
                    info.avvisi.push_back("scartata la corsa con codice "+c+" calendario o linea inesistente");
                    continue;
                }

                std::vector<DatiPassaggio> vettorePassaggi= it->second;
                //ordino i passaggi dentro la corsa, nel file potrebbero non essere ordinati, li ordino per numero sequenze
                algoritmi::randomizedQuickSort(vettorePassaggi, confrontaMinorePassaggi);

                //ora che la corsa in se e per se va bene devo controllare i passaggi della corsa
                for(std::size_t i=1;i<vettorePassaggi.size();i++){
                    //se ho due passaggi con numero di sequenza uguale non va bene
                    //se il primo passaggio arriva dopo la partenza del secondo allora non va bene
                    if((vettorePassaggi[i].sequenza == vettorePassaggi[i-1].sequenza) || (vettorePassaggi[i].arrivo>=vettorePassaggi[i-1].partenza)){
                        info.numCorseScartate++;
                        info.avvisi.push_back("scartata la corsa con codice"+c+" incoerenza tra i suoi passaggi\n");
                        continue;
                    }
                }
                //per ora creaCorsa non lancia eccezione perché i check li abbiamo già fatti qui sopra, questo comportamento
                //è modificabile se dovessimo aggiungere check in futuro, quindi lo sto lasciando fra un try catch just in case
                try{
                    creaCorsa(c, corsa, vettorePassaggi);
                    info.numCorse++;
                } catch(std::exception& e)
                {
                    info.numCorseScartate++;
                    info.avvisi.push_back("scartata la corsa con codice"+c+" motivo: "+e.what());
                }
            }
        } 

        void creaCorsa(const std::string& codiceCorsa, const DatiCorsa& dati, const std::vector<DatiPassaggio>& passaggi)
        {   
            //per prima cosa faccio un controllo rapido per vedere se c'è la destinazione della corsa, se non c'è la devo prendere
            std::string direzione = dati.direzione;
            if (direzione.empty()) //se non c'è la destinazone mi piglio l'ultima fermata come tale, uso cercaFermata che torna un puntatore, poi chiamo getNome
                direzione = reteTmp->cercaFermata(passaggi.back().codiceFermata)->getNome();
            //ora prendo il codice percorso, la politica è questa
            //SE ne esiste già uno con le stesse info, aggiungo la corsa a quello
            //SE non ne esiste lo creo nuovo
            //Due percorsi linea sono uguali se appartengono alla stessa linea e hanno gli stessi passaggi con lo stesso capolinea
            try{
                std::string codicePercorso = getCodicePercorso(dati.codiceLinea, passaggi, direzione);
                std::vector<orariPassaggi> orari;
                orari.reserve(passaggi.size());
                for (const DatiPassaggio& p : passaggi)
                orari.push_back(orariPassaggi{p.arrivo, p.partenza});
                reteTmp->creaCorsaGTFS(dati.codiceLinea, codicePercorso, codiceCorsa, dati.codiceCalendario, orari);
            }catch(std::exception& e)
            {
                throw e;
            }
        }


        std::string getCodicePercorso(const std::string& codiceLinea, const std::vector<DatiPassaggio>& passaggi, const std::string& direzione)
        {   
           auto it = percorsi.find(codiceLinea);
           if(it == percorsi.end())
                throw NonEsiste("La linea di codice"+codiceLinea);
            std::map<std::vector<std::string>, std::string> percorsiLinea = it->second;
            //ricordiamo che percorsiLinea è una mappa che associa per ogni sequenza di codici fermate un codice percorso corrispondente
            //allora creo il vettore di codici fermate
            std::vector<std::string> fermate;
            fermate.reserve(passaggi.size()); //ovviamente ha max la stessa dimensione di passaggi (dato che passaggio : fermata)
            for(const DatiPassaggio& d: passaggi)
            {
                fermate.push_back(d.codiceFermata);
            } 
            auto iter = percorsiLinea.find(fermate);
            if(iter == percorsiLinea.end())
            {   
                //creo un nuovo percorso con codice = coidicelinea + p + numeropercorsi
                std::string codicePercorso = codiceLinea + "_P" + std::to_string(percorsiLinea.size() + 1);
                reteTmp->creaPercorsoLineaGTFS(codiceLinea, codicePercorso, fermate); //lo metto nella rete
                percorsiLinea.emplace(std::move(fermate), codicePercorso); //lo metto fra i percoesi
                info.numPercorsi++; //aggiungo alle info
                return codicePercorso;
            }
            //se c'è gia, gli torno il codice
            return iter->second;
        }

        void svuotaDatiProvvisori()
        {
            corse.clear();
            passaggi.clear();
            corseProblematiche.clear();
            percorsi.clear();
        }

        void verificaImportazione()
        {
        for (const std::string& a : reteTmp->verificaImportazione())
            info.avvisi.push_back(a);
        }

        bool ImportatoreGTFS::leggiFile(LettoreFileGTFS& lettore, const std::string& cartella, const std::string& nomeFile, bool obbligatorio)
        {
            std::string percorso = cartella + "/" + nomeFile;

             if (!std::ifstream(percorso))
            {
                if (obbligatorio)
                    throw ErroreImportazione("Manca il file obbligatorio " + nomeFile);
                return false;   
            }
            lettore.leggi(percorso);   // lancia ErroreImportazione se manca una colonna obbligatoria

            if (lettore.getRigheScartate() > 0)
                info.avvisi.push_back(nomeFile + ": " + std::to_string(lettore.getRigheScartate()) + " righe scartate su" + std::to_string(lettore.getRigheLette()));
            for (const std::string& a : lettore.getAvvisi())
                info.avvisi.push_back(a);
            return true;
        }
        
            
};
#endif