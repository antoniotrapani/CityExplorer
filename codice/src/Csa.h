#ifndef CSA_H
#define CSA_H

#include <cstddef>
#include <limits>
#include <vector>

#include "GrafoRete.h"
#include "Orario.h"
#include "Posizione.h"
#include "Data.h"

// Un passo dell'itinerario calcolato: un tratto a piedi o a bordo di una corsa.
// Il Planner lo converte poi nelle classi Tratta del dominio.
struct PassoItinerario
{
    enum class Tipo { PIEDI, MEZZO };

    static constexpr std::size_t NESSUNA = std::numeric_limits<std::size_t>::max(); //nessuna è fissato al max di size_t
    Tipo tipo;
    std::size_t fermataDa = NESSUNA;   //inizia da nessuna, corrisponde ad indice di fermata da cui si parte
    std::size_t fermataA  = NESSUNA;   //inizia da nessuna, corrisponde ad indice di fermata a cui si arriva
    Orario partenza;                   
    Orario arrivo;                     
    std::size_t corsa = NESSUNA; //da impostare solo se tipo = MEZZO
    double metri = 0; //solo per tipo = PIEDI
};
//struttura che serve per ricordarci il modo migliore tramite cui si è arrivati a una data fermata
struct Provenienza
    {
        enum class Tipo { NESSUNA, DA_PARTENZA, MEZZO, PIEDI } tipo = Tipo::NESSUNA;
        std::size_t connSalita  = PassoItinerario::NESSUNA;   // MEZZO: connessione su cui si è saliti
        std::size_t connDiscesa = PassoItinerario::NESSUNA;   // MEZZO: connessione su cui si è scesi
        std::size_t fermataDa   = PassoItinerario::NESSUNA;   // PIEDI: fermata da cui si è partiti a piedi
        int partenza = 0;                    // PIEDI / DA_PARTENZA: minuto di inizio camminata
        double metri = 0;                    // PIEDI / DA_PARTENZA
    };


class CSA
{
public:
    explicit CSA(const GrafoRete& grafo);
    //funzione che ritorna tutti i passoitinerario di cui è composto un itinerario, poi li convertiamo in tratte
    std::vector<PassoItinerario> cerca(Posizione& partenza, Posizione& arrivoRichiesta, Orario orarioPartenza, double distanzaMaxPiedi, Data dataViaggio);
    static constexpr int INFINITO = std::numeric_limits<int>::max() / 2;
    static constexpr std::size_t NESSUNA = PassoItinerario::NESSUNA;

private:
    
    

    const GrafoRete& grafo;

    //vect per l'algoritmo, la dim è uguale a quella delle fermate, per ogni fermata
    //arrivo[i] ci indica il minuto migliore a cui si può arrivare alla fermata di indice i, in qualunque modo
    std::vector<int> arrivo; //questo ci serve per capire se posso salire o no in un dato mezzo che si trova alla
    //fermata i, se ci arrivo prima che parta allora posso farlo, quindi mi andro a controllare che arrivo[i] <= partenza
    //stesso per arrivo ma tiene conto solo dei mezzi, no a piedi. Questa cosa ci serve perché abbiamo implementato la politica
    //per cui un tratto a piedi lo posso fare solo se sono sceso da un mezzo, questo perché avevamo problemi col fatto
    //che sennò non rispettavamo distanzaMaxPiedi, perché il counter si azzera ogni fermata, il CSA ottimizzato solo
    //sul tempo di percorrenza (in minuti) prende scelta locale migliore e scarta le altre, quindi non potevamo nemmeno
    //tornare indietro, la soluzione sarebbe farlo multi criterio, magari seconda it
    std::vector<int> arrivoMezzo; //quindi questo indica arrivoMezzo[i] indica il minuto minore in cui scendo con un mezzo in i
    std::vector<Provenienza> daDove; //è sempre indicizzato per indice fermata, daDove[i] come si è arrivata ad i, per tempo minore
    std::vector<Provenienza> daDoveMezzo;//daDoveMezzo[i] da quale CORSA si è scesi in i, è per i mezzi
    std::vector<std::size_t> salita; //questa struttura invece è legata alle corse ed indica in quale fermata sono salito sulla corsa c, quindi è 
    //regolata per le corse, cioè si usa con indice corsa non indice fermata
    std::vector<int> minutiAllaMeta;  // minutiAllaMeta[s] = minuti a piedi da s all'arrivo (INFINITO se troppo lontana)
    std::vector<double> metriAllaMeta; //stessa di prima ma con i mt. a piedi

    
    void inizializza(Posizione& partenza, Posizione& arrivoRichiesta, int t0, double distanzaMax);
    std::vector<PassoItinerario> ricostruisci(std::size_t fermataFinale, int t0) const;
};

#endif
