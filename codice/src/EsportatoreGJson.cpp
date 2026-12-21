#include "EsportatoreGJson.h"

#include <cmath>

#include "Itinerario.h"
#include "TipoMezzo.h"
#include "TrattaAPiedi.h"
#include "TrattaMezzo.h"

using json = nlohmann::json;

std::string EsportatoreGJson::esporta(const Itinerario& itinerario)
{
    // l'esportatore si può riusare: si riparte da zero a ogni esportazione
    features = json::array();
    isPrimaTratta = true;

    // ogni tratta chiama la visita giusta (doppio dispatch)
    itinerario.accetta(*this);

    // segnaposto di partenza e di arrivo, ricavati dalle tratte visitate
    if (!isPrimaTratta)   // almeno una tratta visitata
    {
        features.push_back(punto(posIniziale, "Partenza", "#2e7d32"));
        features.push_back(punto(posFinale, "Arrivo", "#c62828"));
    }

    json collezione = {
        {"type", "FeatureCollection"},
        {"features", features}
    };

    return collezione.dump(2);   // testo con indentazione di 2 spazi
}

// ---------------------------------------------------------------------------
// Visite
// ---------------------------------------------------------------------------
void EsportatoreGJson::visita(const TrattaAPiedi& tratta)
{
    registraEstremi(tratta.getPosizioneInizio(), tratta.getPosizioneFine());

    json feature = {
        {"type", "Feature"},
        {"geometry", linea(tratta.getPosizioneInizio(), tratta.getPosizioneFine())},
        {"properties", {
            {"tipo", "piedi"},
            {"partenza", tratta.getOrarioInizio().stampaOrario()},
            {"arrivo", tratta.getOrarioFine().stampaOrario()},
            {"metri", std::lround(tratta.getDistanzaAPiedi())},
            // stile (simplestyle-spec): tratteggiato grigio
            {"stroke", "#757575"},
            {"stroke-width", 3},
            {"stroke-dasharray", "5,5"}
        }}
    };
    features.push_back(std::move(feature));
}

void EsportatoreGJson::visita(const TrattaMezzo& tratta)
{
    const infoFermata& salita  = tratta.getFermataSalita();
    const infoFermata& discesa = tratta.getFermataDiscesa();
    const infoCorsa& corsa     = tratta.getCorsa();

    registraEstremi(salita.pos, discesa.pos);

    json feature = {
        {"type", "Feature"},
        {"geometry", linea(salita.pos, discesa.pos)},
        {"properties", {
            {"tipo", "mezzo"},
            {"mezzo", nomeMezzo(corsa.tipoMezzo)},
            {"linea", corsa.codiceLinea},
            {"direzione", corsa.direzione},
            {"salita", salita.nomeFermata},       // eventuali virgolette nel nome le gestisce nlohmann
            {"discesa", discesa.nomeFermata},
            {"partenza", tratta.getOrarioInizio().stampaOrario()},
            {"arrivo", tratta.getOrarioFine().stampaOrario()},
            // stile: linea piena, più spessa
            {"stroke", "#66AEBA"},
            {"stroke-width", 5}
        }}
    };
    features.push_back(std::move(feature));
}


json EsportatoreGJson::coordinate(const Posizione& p)
{
    return json::array({p.getLongitudine(), p.getLatitudine()});   // [lon, lat]!
}

json EsportatoreGJson::linea(const Posizione& da, const Posizione& a)
{
    return {
        {"type", "LineString"},
        {"coordinates", json::array({coordinate(da), coordinate(a)})}
    };
}

json EsportatoreGJson::punto(const Posizione& p, const std::string& nome, const std::string& colore)
{
    return {
        {"type", "Feature"},
        {"geometry", {
            {"type", "Point"},
            {"coordinates", coordinate(p)}
        }},
        {"properties", {
            {"nome", nome},
            {"marker-color", colore}
        }}
    };
}

void EsportatoreGJson::registraEstremi(const Posizione& da, const Posizione& a)
{
    if (isPrimaTratta)
    {
        posIniziale = da;
        isPrimaTratta = false;
    }
    posFinale = a;   // le tratte arrivano in ordine: l'ultima assegnazione è la fine del viaggio
}