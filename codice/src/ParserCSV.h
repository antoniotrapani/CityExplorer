#ifndef PARSERCSV_H
#define PARSERCSV_H

#include <string>
#include <vector>

class ParserCSV
{
public:
    
    static std::vector<std::string> dividiRiga(const std::string& riga);

    // Toglie il '\r' finale nei file windows
    static void togliRitornoFinale(std::string& riga);

    // controlla se c'è il BOM all'inizio del file e lo toglie in caso
    static void togliBOM(std::string& riga);

    static std::string togliSpazi(const std::string& s);
};

#endif