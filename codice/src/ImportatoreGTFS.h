#ifndef IMPORTATOREG_T_F_S_H
#define IMPORTATOREG_T_F_S_H

#include<vector>
#include<unordered_map>
#include<unordered_set>
#include "ControllerRete.h"
#include "Data.h"
#include "Posizione.h"
#include "LettoreFileGTFS.h"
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
        void passaggioLetto(const std::string& codiceCorsa, int sequenza, const std::string& codiceFermata, Orario arrivo, Orario partenza);
        void fermataLetta(const std::string& codice, const std::string& nome, const Posizione& pos);
        void eccezioneLetta(const std::string& codiceCalendario, const Data& data, bool attivo);
        void passaggioScartato(const std::string& codiceCorsa);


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

        void creaCorse(){
            //mi serve un vettore sempre ordinato nello stesso modo (fra diverse importazioni) di corse
            //l'idea è che i percorsi a cui le corse appartengono vengano creati a partire da queste ultime
            //a questo punto, io vedo la corsa c1 e creo percorso associato (linea1_p1), alla prossima importazione
            //vorrei che il codice linea1_p1 sia associato allo stesso percorso a cui era associato prima
            //sicche i percorsi li scorro e li vedo in ordine di come scorro le corse, voglio le corse ordinate
            //quindi creo un vettore di appoggio coi codici delle corse e li ordino alfabeticamente
            std::vector<std::string> codici;
            codici.reserve(corse.size());
            for(const auto & [codice,dati]:corse){
                codici.push_back(codice); //prendo i codici corsa
            }
            //sorting delle corse
            //che ordinamento conviene? è un vettore di stringhe
        }
};
#endif