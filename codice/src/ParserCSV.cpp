#include "ParserCSV.h"

#include <utility>

#include "Eccezioni.h"

//leggo una riga e la divido basandomi sulle virgole
std::vector<std::string> ParserCSV::dividiRiga(const std::string& riga)
{
    // vettore dei campi già controllati
    std::vector<std::string> campi;
    std::string corrente;

    //Se era tra virgolette lo devo tenere assieme anche se ho una virgola
    bool traVirgolette = false;   

    //se il campo che stavo analizzando era tra le virgolette, questo mi serve per capire se devo conservare gli spazi o no
    bool eraApici = false;     


    for (std::size_t i = 0; i < riga.size(); ++i)
    {
        char c = riga[i];

        if (traVirgolette)
        {
            if (c == '"')
            {
                // "" dentro le virgolette = una virgoletta vera
                //se non siamo alla fine e il successivo è una virgoletta quindi se entro qui trovo qualcosa tipo """
                //questo serve a distinguere se ho successioni di "" senza che cambiamo campo
                if (i + 1 < riga.size() && riga[i + 1] == '"')
                {
                    corrente += '"';
                    ++i;                      // salta la seconda virgoletta
                }
                else
                {
                    traVirgolette = false;    // fine del campo tra virgolette
                }
            }
            else
            {
                corrente += c;                // anche le virgole qui sono testo
            }
        }
        else
        {
            if (c == ',')
            {
                // fine del campo, se era tra virgolette non tolgo gli spazi 
                campi.push_back(eraApici ? std::move(corrente) : togliSpazi(corrente));
                corrente.clear();
                eraApici = false;
            }
            //questo se ho le virgolette e corrente è vuoto (al massimo solo spazi)
            else if (c == '"' && togliSpazi(corrente).empty())
            {
                // virgoletta all'inizio del campo (eventualmente dopo spazi): inizia la parte quotata
                corrente.clear();
                traVirgolette = true;
                eraApici = true;
            }
            else if (eraApici && (c == ' ' || c == '\t'))
            {
                // spazi tra la virgoletta di chiusura e la virgola: si ignorano
            }
            else
            {
                corrente += c;
            }
        }
    }

    //non ho chiuso le virgolette alla fine di tutto
    if (traVirgolette)
        throw ErroreImportazione("Virgolette non chiuse nella riga: " + riga);

    // l'ultimo campo non è seguito da una virgola
    campi.push_back(eraApici ? std::move(corrente) : togliSpazi(corrente));
    return campi;
}


void ParserCSV::togliRitornoFinale(std::string& riga)
{
    if (!riga.empty() && riga.back() == '\r')
        riga.pop_back();
}

void ParserCSV::togliBOM(std::string& riga)
{
    // il BOM UTF-8 sono i tre byte EF BB BF
    if (riga.size() >= 3 &&
        static_cast<unsigned char>(riga[0]) == 0xEF &&
        static_cast<unsigned char>(riga[1]) == 0xBB &&
        static_cast<unsigned char>(riga[2]) == 0xBF)
    {
        riga.erase(0, 3);
    }
}

//toglie gli spazi all'inizio e alla fine della stringa lasciando solo quelli in mezzo
std::string ParserCSV::togliSpazi(const std::string& s)
{
    //cerco il primo carattere che non è uno spazio né una tabulazione, se non ne trova allora restituisce npos
    std::size_t inizio = s.find_first_not_of(" \t");
    if (inizio == std::string::npos)
        //ritorna la stringa vuota se non ci sono caratteri oltre a spazi e tabulazioni
        return "";                                    

    std::size_t fine = s.find_last_not_of(" \t");
    //ritorna tutti i caratteri al centro
    return s.substr(inizio, fine - inizio + 1);
}