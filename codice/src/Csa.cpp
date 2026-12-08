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
    std::size_t n = grafo.numeroFermate();
    arrivo.assign(n, INFINITO); //per tutte le fermate, tempo di arrivo minore inizzializzaot a infinito
    arrivoMezzo.assign(n, INFINITO);
    daDove.assign(n, Provenienza{}); //tutte vuote 
    daDoveMezzo.assign(n, Provenienza{});
    salita.assign(grafo.numeroCorse(), NESSUNA); //per ogni corsa ci metto che non sono salito da nessuna fermata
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
std::vector<PassoItinerario> CSA::cerca(Posizione& partenza, Posizione& arrivoRichiesta, Orario orarioPartenza, double distanzaMaxPiedi, Data dataViaggio)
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

    for (std::size_t i = indiceConn; i < conn.size(); ++i)
    {
        const ConnessioneMezzo& c = conn[i];
        //da qui in poi ogni connessione arriva dopo il migliore già trovato, programmazz dinamica
        if (c.oOrigine.getMinuti() >= migliore)
            break; //cioè, se già siamo peggio di migliore, skippo da qua in poi, non controllo

        // (qui andrà il controllo del calendario: se la corsa non circola, continue)
        const infoCorsa& ic = grafo.getCorsa(c.indiceCorsa);
        if(!ic.Calendario.verificaAttivoData(dataViaggio))
            continue;

        bool aBordo = (salita[c.indiceCorsa] != NESSUNA);
        bool inFermata = (arrivo[c.indiceFermataOrigine] <= c.partenza.getMinuti());

        if (!aBordo && !inFermata)
            continue;                                   // connessione non raggiungibile

        if (!aBordo)
            salita[c.indiceCorsa] = i;                  // si sale sulla corsa qui

        std::size_t a = c.indiceFermataDestinazione;
        int ta = c.arrivo.getMinuti();

        if (ta >= arrivoMezzo[a])
            continue;                                   // scendere qui non migliora niente

        // scendere qui è il modo migliore trovato finora per scendere in a
        Provenienza discesa;
        discesa.tipo = Provenienza::Tipo::MEZZO;
        discesa.connSalita = salita[c.indiceCorsa];
        discesa.connDiscesa = i;

        arrivoMezzo[a] = ta;
        daDoveMezzo[a] = discesa;

        if (ta < arrivo[a])
        {
            arrivo[a] = ta;
            daDove[a] = discesa;
        }

        // da a si può raggiungere la meta a piedi?
        if (minutiAllaMeta[a] != INFINITO && ta + minutiAllaMeta[a] < migliore)
        {
            migliore = ta + minutiAllaMeta[a];
            fermataFinale = a;
            soloPiedi = false;
        }

        // da a si può proseguire a piedi verso le fermate vicine
        for (const ConnessionePiedi& p : grafo.getConnessioniPiedi(a))
        {
            if (p.metri > distanzaMaxPiedi)
                break;                                  // righe ordinate per distanza

            std::size_t v = p.indiceFermataDestinazione;
            int tv = ta + p.minuti;
            if (tv < arrivo[v])
            {
                arrivo[v] = tv;
                daDove[v].tipo = Provenienza::Tipo::PIEDI;
                daDove[v].fermataDa = a;
                daDove[v].partenza = ta;
                daDove[v].metri = p.metri;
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
    PassoItinerario ultimo;
    ultimo.tipo = PassoItinerario::Tipo::PIEDI;
    ultimo.fermataDa = fermataFinale;
    ultimo.partenza = Orario(arrivoMezzo[fermataFinale]);
    ultimo.arrivo = Orario(migliore);
    ultimo.metri = metriAllaMeta[fermataFinale];
    passi.push_back(ultimo);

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
std::vector<PassoItinerario> RicercaCSA::ricostruisci(std::size_t fermataFinale, int t0) const
{
    const std::vector<ConnessioneMezzo>& conn = grafo.getConnessioniMezzi();
    std::vector<PassoItinerario> passi;

    std::size_t corrente = fermataFinale;
    bool scesoDaMezzo = true;   // true → usa daDoveMezzo, false → usa daDove
    bool finito = false;

    while (!finito)
    {
        const Provenienza& p = scesoDaMezzo ? daDoveMezzo[corrente] : daDove[corrente];
        PassoItinerario passo;

        switch (p.tipo)
        {
        case Provenienza::Tipo::DA_PARTENZA:
            // primo tratto: dal punto di partenza a questa fermata
            passo.tipo = PassoItinerario::Tipo::PIEDI;
            passo.fermataA = corrente;
            passo.partenza = Orario(t0);
            passo.arrivo = Orario(arrivo[corrente]);
            passo.metri = p.metri;
            finito = true;
            break;

        case Provenienza::Tipo::MEZZO:
        {
            const ConnessioneMezzo& su = conn[p.connSalita];
            const ConnessioneMezzo& giu = conn[p.connDiscesa];
            passo.tipo = PassoItinerario::Tipo::MEZZO;
            passo.fermataDa = su.indiceFermataOrigine;
            passo.fermataA = giu.indiceFermataDestinazione;
            passo.partenza = su.partenza;
            passo.arrivo = giu.arrivo;
            passo.corsa = su.indiceCorsa;
            corrente = su.indiceFermataOrigine;   // si continua da dove si è saliti
            scesoDaMezzo = false;                 // ci si poteva essere arrivati in qualunque modo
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
            break;

        case Provenienza::Tipo::NESSUNA:
            throw std::logic_error("RicercaCSA: catena di provenienza interrotta");
        }

        passi.push_back(passo);
    }

    std::reverse(passi.begin(), passi.end());   // erano dalla fine all'inizio
    return passi;
}
