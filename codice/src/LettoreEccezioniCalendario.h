#ifndef LETTOREECCEZIONICALENDARIO_H
#define LETTOREECCEZIONICALENDARIO_H
#include"LettoreFileGTFS.h"
#include"ImportatoreGTFS.h"
#include "Eccezioni.h"
#include "Data.h"
class LettoreEccezioniCalendario : public LettoreFileGTFS
{   
    private:
    ImportatoreGTFS importatore;
    std::size_t iCodice, iData, iTipo;
    public:
    explicit LettoreEccezioniCalendario(ImportatoreGTFS& i): importatore(i){};
    void LettoreEccezioniCalendario::preparaColonne()
    {
        iCodice = colonna("service_id");
        iData   = colonna("date");
        iTipo   = colonna("exception_type");
    }

    void LettoreEccezioniCalendario::elaboraRiga(const std::vector<std::string>& c)
    {
        const std::string& tipo = campo(c, iTipo);
        if (tipo != "1" && tipo != "2")
            throw ErroreImportazione("exception_type non valido: '" + tipo + "'");

        
        importatore.eccezioneLetta(campo(c, iCodice), Data::daStringaGTFS(campo(c, iData)), tipo == "1");
    }
};
#endif
