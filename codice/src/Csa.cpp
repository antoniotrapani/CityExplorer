#include "CSA.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>

CSA::CSA(const GrafoRete& grafo) : grafo(grafo)
{}
//Inizializzo gli array di lavoro con le fermate vicine a partenza e arrivo
void CSA::inizializza(Posizione& partenza, Posizione& arrivoRichiesta, int t0, double distanzaMax)
{
    //numero di fermate totali
    std::size_t n = grafo.getNumeroFermate();
    arrivo.assign(n, INFINITO); //per tutte le fermate, tempo di arrivo minore inizzializzaot a infinito
    arrivoMezzo.assign(n, INFINITO);
    daDove.assign(n, Provenienza{}); //tutte vuote 
    daDoveMezzo.assign(n, Provenienza{});
    salita.assign(grafo.getNumeroCorse(), NESSUNA); //per ogni corsa ci metto che non sono salito da nessuna fermata
    minutiAllaMeta.assign(n, INFINITO); //stesso di prima
    metriAllaMeta.assign(n, 0.0); //stesso di prima

    //l'idea è che all'inizio l'alg parte cercando di andare tutto a piedi, allora per prima cosa iniziaizzo gli array
    //coi tratti solo a piedi, mi salvo: le fermate che posso raggiungere a piedi dalla fermata iniziale
    //e le fermate che possono raggiungere a piedi la meta
    for (std::size_t i = 0; i<n; i++)
    {
        const Posizione& pos = grafo.getFermata(i).pos;

        //calcolo tutte le fermate raggiungibili a pieid dalla partenza che rispettano la distanzaMax a piedi
        double dPartenza = partenza.calcolaDistanza(pos);
        if (dPartenza <= distanzaMax)
        {
            arrivo[i] = t0 + partenza.distanzaMinuti(pos); //arrivo è fissato al tempo precedente + il tempo per andare a piedi
            daDove[i].tipo = Provenienza::Tipo::DA_PARTENZA; //inizializzo da che ci sto arrivando dalla partenza
            daDove[i].partenza = t0; //parto da t0
            daDove[i].metri = dPartenza; //percorrendo dPartenza a piedi
        }
        //mi ricordo le fermate da cui si arriva a piedi alla fine
        double dArrivo = arrivoRichiesta.calcolaDistanza(pos); //avrebbe senso fare pos.calcolaDistanza(arrivo) perché io faccio il tratto a piedi in quel verso , ma è uguale in questa it
        if (dArrivo <= distanzaMax) //stessa cosa che su
        {
            minutiAllaMeta[i] = arrivoRichiesta.distanzaMinuti(pos);
            metriAllaMeta[i] = dArrivo;
        }
    }
}

//Algoritmo di ricerca; la regola che abbiamo deciso è che ogni tratto a piedi è lungo al massimo distanzaMaxPiedi e due tratti a piedi non sono mai consecutivi.
//I collegamenti a piedi e l'ultimo tratto verso la meta partono solo da una fermata in cui si è SCESI da un mezzo (arrivoMezzo),
//per SALIRE su un mezzo basta essere in fermata in qualunque modo.
std::vector<PassoItinerario> CSA::cerca( Posizione& partenza, Posizione& arrivoRichiesta, Orario orarioPartenza, double distanzaMaxPiedi, Data dataViaggio)
{
    int t0 = orarioPartenza.getMinuti(); //inizio segnandomi l'orario da cui parto e inizializzando i vettori
    inizializza(partenza, arrivoRichiesta, t0, distanzaMaxPiedi);

    //mi serve fissare il miglior tempo di arrivo alla destinazione
    int migliore = INFINITO;
    std::size_t fermataFinale = NESSUNA;//salvo anche l'ultima fermata a cui sono sceso, per ora NESSUNA
    bool soloPiedi = false; //ricordo se devo andare solo a piedi, cioè se conviene farlo

    //prima vedo se mi conviene andare direttamente a piedi da A a B.
    double dDiretta = partenza.calcolaDistanza(arrivoRichiesta);
    if (dDiretta <= distanzaMaxPiedi)
    {
        migliore = t0 + partenza.distanzaMinuti(arrivoRichiesta); //per ora mi segno questo come migliore
        soloPiedi = true; //e metto flag a true
    }
    const std::vector<ConnessioneMezzo>& conn = grafo.getConnessioniMezzi(); 
    

    //per prima cosa prendo la PRIMA connessione che parte DOPO t0, siccome sono ordinate non mi serve nemmno
    //cercare un minimo, mi basta prendere la prima dopo o allo stesso t0
    //TODO: QUESTA COSA LA POTREMMO ANCHE FARE CON UNA BINARY SEARCH DATO CHE è ORDINATA
    //è implementata per il btree, da valutare se vogliamo fare una funziona accessoria che chiamiamo in entrambi i punti
    std::size_t indiceConn = conn.size();

    for(std::size_t i = 0; i<conn.size(); i++)
    {   
        int tmpMin = conn[i].oOrigine.getMinuti();
        if(tmpMin >= t0)
            {
                indiceConn = i;
                break;
            }
    }

    //qui parto da indiceConn perché le connessioni dopo hanno tempo di arrivo minore e quindi non le posso prendere
    for (std::size_t i = indiceConn; i < conn.size(); ++i)
    {
        const ConnessioneMezzo& c = conn[i];
        //da qui in poi ogni connessione arriva dopo il migliore già trovato, programmazz dinamica
        if (c.oOrigine.getMinuti() >= migliore)
            break; //cioè, se già siamo peggio di migliore, skippo da qua in poi, non controllo

        //controllo che la connessione della corsa sia valida quel giorno, altrimenti passo ad analizzare la connessione successiva
        const infoCorsa& ic = grafo.getCorsa(c.indiceCorsa);
        if(!ic.Calendario.verificaAttivoData(dataViaggio))
            continue;


        // se aBordo è falsa non sono salito su nessun mezzo per ora
        bool aBordo = (salita[c.indiceCorsa] != NESSUNA);

        // se inFermata è falsa allora non è possibile arrivare alla fermata prima che la corsa parta
        bool inFermata = (arrivo[c.indiceFermataOrigine] <= c.oOrigine.getMinuti());

        //non sono salito da nessuna parte e non ci arrivo in tempo quindi non posso prendere la connessione e passo ad analizzare la prossima
        if (!aBordo && !inFermata)
            continue;                                  

        //se posso salire su una corsa allora lo faccio
        if (!aBordo)
            salita[c.indiceCorsa] = i;                  

        //indice della fermata di arrivo della connessione
        std::size_t arrivoConnessione = c.indiceFermataDestinazione;

        //tempoArrivo è il tempo che ci mette il passaggio che prendo ad arrivare 
        //alla fermata destinazione della connessione, e non dell'arrivo totale
        int tempoArrivo = c.oDestinazione.getMinuti();

        // scendere qui migliora? arrivo mezzo è il tempo migliore per arrivare
        //se ci metto più tempo allora passo oltre
        if (tempoArrivo >= arrivoMezzo[arrivoConnessione])
            continue;                                   


        // scendere qui è il modo migliore trovato finora per scendere in arrivoConnessione (la fermata di arrivo della connessione c)
        Provenienza discesa;
        discesa.tipo = Provenienza::Tipo::MEZZO;
        discesa.connSalita = salita[c.indiceCorsa];
        discesa.connDiscesa = i;

        arrivoMezzo[arrivoConnessione] = tempoArrivo;
        daDoveMezzo[arrivoConnessione] = discesa;

        //vedo se miglioro rispetto anche ad andare a piedi
        if (tempoArrivo < arrivo[arrivoConnessione])
        {
            arrivo[arrivoConnessione] = tempoArrivo;
            daDove[arrivoConnessione] = discesa;
        }

        // da a si può raggiungere la meta a piedi?
        if (minutiAllaMeta[arrivoConnessione] != INFINITO && tempoArrivo + minutiAllaMeta[arrivoConnessione] < migliore)
        {
            migliore = tempoArrivo + minutiAllaMeta[arrivoConnessione];
            fermataFinale = arrivoConnessione;
            soloPiedi = false;
        }

        //questo ciclo serve per aggiornare la struttura dati
        // da a si può proseguire a piedi verso le fermate vicine
        for (const ConnessionePiedi& p : grafo.getConnessioniPiedi(arrivoConnessione))
        {
            // se ci metto di più break dato che le connessioni sono ordinate 
            if (p.distanzaPiedi > distanzaMaxPiedi)
                break;                                  

            std::size_t vicino = p.indiceFermataDestinazione;
            int tempoVicino = tempoArrivo + p.minutiConnessione;

            //se il tempo che ci metto per arrivare a piedi da dove sono ora per arrivare al vicino è migliore del meglio trovato finora lo segno
            if (tempoVicino < arrivo[vicino])
            {
                arrivo[vicino] = tempoVicino;
                daDove[vicino].tipo = Provenienza::Tipo::PIEDI;
                daDove[vicino].fermataDa = arrivoConnessione;
                daDove[vicino].partenza = tempoArrivo;
                daDove[vicino].metri = p.minutiConnessione;
            }
        }
    }

    // nessuna soluzione
    if (migliore == INFINITO)
        return {};

    // la soluzione migliore è camminare e basta
    if (soloPiedi)
    {
        PassoItinerario passo;
        passo.tipo = PassoItinerario::Tipo::PIEDI;
        passo.partenza = Orario(t0);
        passo.arrivo = Orario(migliore);
        passo.metri = dDiretta;
        return {passo};
    }

    std::vector<PassoItinerario> passi = ricostruisci(fermataFinale, t0);

    // ultimo tratto: dalla fermata in cui si scende fino alla meta, a piedi

    

    //se la destinazione non è una fermata aggiungo l'ultima tratta a piedi altrimenti non lo faccio

    const double sogliaMetri=1.0;
    if(metriAllaMeta[fermataFinale]>=sogliaMetri){
        PassoItinerario ultimo;
        ultimo.tipo = PassoItinerario::Tipo::PIEDI;
        ultimo.fermataDa = fermataFinale;
        ultimo.partenza = Orario(arrivoMezzo[fermataFinale]);
        ultimo.arrivo = Orario(migliore);
        ultimo.metri = metriAllaMeta[fermataFinale];
        passi.push_back(ultimo);
    }
    

    return passi;
}

// ---------------------------------------------------------------------------
// Ricostruzione all'indietro, dalla fermata finale fino al punto di partenza.
//
// Si parte dalla discesa nella fermata finale (daDoveMezzo). Poi:
// - dopo un tratto in MEZZO si guarda come si era arrivati alla fermata di
//   salita, in qualunque modo (daDove);
// - dopo un tratto a PIEDI si guarda da quale mezzo si era scesi nella
//   fermata da cui si è partiti a piedi (daDoveMezzo).
// ---------------------------------------------------------------------------
std::vector<PassoItinerario> CSA::ricostruisci(std::size_t fermataFinale, int t0) const
{
    const std::vector<ConnessioneMezzo>& conn = grafo.getConnessioniMezzi();
    std::vector<PassoItinerario> passi;

    std::size_t corrente = fermataFinale;
    // se siamo scesi da un mezzo mi devo ricordare quale mezzo ho usato 
    bool scesoDaMezzo = true;   
    bool finito = false;

    while (!finito)
    {
    
        const Provenienza& p = scesoDaMezzo ? daDoveMezzo[corrente] : daDove[corrente];

        PassoItinerario passo;

        switch (p.tipo)
        {
        // caso se parto dalla posizione iniziale, dato che analizzo a ritroso questo è il caso finale e quindi dopo ho finito
        case Provenienza::Tipo::DA_PARTENZA:
            // se la posizione iniziale è una fermata non creo il collegamento a piedi per arrivarci
            if(p.metri<1.0){
                finito=true;
                break;
            }
            // primo tratto: dal punto di partenza a questa fermata
            passo.tipo = PassoItinerario::Tipo::PIEDI;
            passo.fermataA = corrente;
            passo.partenza = Orario(t0);
            passo.arrivo = Orario(arrivo[corrente]);
            passo.metri = p.metri;
            finito = true;
            passi.push_back(passo);
            break;

        case Provenienza::Tipo::MEZZO:
        {
            const ConnessioneMezzo& fermataIniziale = conn[p.connSalita];
            const ConnessioneMezzo& fermataFinale = conn[p.connDiscesa];
            passo.tipo = PassoItinerario::Tipo::MEZZO;
            passo.fermataDa = fermataIniziale.indiceFermataOrigine;
            passo.fermataA = fermataFinale.indiceFermataDestinazione;
            passo.partenza = fermataIniziale.oOrigine;
            passo.arrivo = fermataFinale.oDestinazione;
            passo.corsa = fermataIniziale.indiceCorsa;
            corrente = fermataIniziale.indiceFermataOrigine;   // si continua da dove si è saliti
            scesoDaMezzo = false;                 // ci si poteva essere arrivati in qualunque modo
            passi.push_back(passo);
            break;
        }

        case Provenienza::Tipo::PIEDI:
            passo.tipo = PassoItinerario::Tipo::PIEDI;
            passo.fermataDa = p.fermataDa;
            passo.fermataA = corrente;
            passo.partenza = Orario(p.partenza);
            passo.arrivo = Orario(arrivo[corrente]);
            passo.metri = p.metri;
            corrente = p.fermataDa;
            scesoDaMezzo = true;                  // a piedi si parte solo dopo essere scesi
            passi.push_back(passo);
            break;

        case Provenienza::Tipo::NESSUNA:
            throw ErroreLogico("CSA: ho un passo con provenienza nessuna");
        }

    }

    //l'ho esplorato al contrario quindi inverto l'ordine
    std::reverse(passi.begin(), passi.end());   
    return passi;
}
