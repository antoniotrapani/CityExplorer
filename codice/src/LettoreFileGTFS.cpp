#include "LettoreFileGTFS.h"

#include <fstream>
#include <stdexcept>

#include "Eccezioni.h"
#include "ParserCSV.h"

// ---------------------------------------------------------------------------
// Il metodo template
// ---------------------------------------------------------------------------
void LettoreFileGTFS::leggi(const std::string& percorsoFile)
{
    nomeFile = percorsoFile;
    colonne.clear();
    righeLette = 0;
    righeScartate = 0;
    avvisi.clear();


    std::ifstream file(percorsoFile);
    if (!file)
        throw ErroreImportazione("Impossibile aprire il file " + percorsoFile);

    // 1. intestazione
    std::string riga;
    if (!std::getline(file, riga))
        throw ErroreImportazione("File vuoto: " + percorsoFile);
	
	//in questo modo ho la mappa delle colonne pronta
    leggiIntestazione(riga);

    //ogni sottoclasse del template method definisce la sua versione di preparaColonne così capisce quale campo gli serve e quindi quale indice di colonna deve andare ad analizzare
    preparaColonne();

    // 3. righe di dati, una alla volta (anche file da centinaia di MB)
    std::size_t numeroRiga = 1;   // l'intestazione è la riga 1
    while (std::getline(file, riga))
    {
        ++numeroRiga;
        ParserCSV::togliRitornoFinale(riga);

		// se la riga è vuota passo oltre
        if (ParserCSV::togliSpazi(riga).empty())
            continue;                              


        ++righeLette;
        try
        {
            std::vector<std::string> campi = ParserCSV::dividiRiga(riga);

			//funzione delle sottoclassi
            elaboraRiga(campi);         
        }
        catch (const std::exception& e)         
        {
            scartaRiga(numeroRiga, e.what());
        }
    }
}


void LettoreFileGTFS::leggiIntestazione(std::string riga)
{
    ParserCSV::togliBOM(riga);
    ParserCSV::togliRitornoFinale(riga);

    std::vector<std::string> nomi = ParserCSV::dividiRiga(riga);
    for (std::size_t i = 0; i < nomi.size(); ++i)
		//associamo nella mappa il nome della colonne all'indice che troviamo nel file
        colonne[ParserCSV::togliSpazi(nomi[i])] = i;
}


std::size_t LettoreFileGTFS::colonna(const std::string& nome) const
{
    auto it = colonne.find(nome);
    if (it == colonne.end())
        throw ErroreImportazione("Nel file " + nomeFile + " manca la colonna obbligatoria '" + nome + "'");
    return it->second;
}

std::size_t LettoreFileGTFS::colonnaFacoltativa(const std::string& nome) const
{
    auto it = colonne.find(nome);
    return (it == colonne.end()) ? NESSUNA_COLONNA : it->second;
}

//dato il campo e l'indice di colonna prendo il valore
const std::string& LettoreFileGTFS::campo(const std::vector<std::string>& riga, std::size_t indice)
{
    static const std::string VUOTO;   
    if (indice == NESSUNA_COLONNA || indice >= riga.size())
        return VUOTO;
    return riga[indice];
}


//se non ho troppi avvisi segno che ho scartato la riga
void LettoreFileGTFS::scartaRiga(std::size_t numeroRiga, const std::string& motivo)
{
    ++righeScartate;
    if (avvisi.size() < MAX_AVVISI)
        avvisi.push_back(nomeFile + ", riga " + std::to_string(numeroRiga) + ": " + motivo);
}