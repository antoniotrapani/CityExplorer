#ifndef LETTORE_LINEE_H
#define LETTORE_LINEE_H

#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "LettoreFileGTFS.h"
#include "Contesto.h"
#include "ImportatoreGTFS.h"
#include "TipoMezzo.h"

class LettoreLinee : public LettoreFileGTFS
{
public:
    explicit LettoreLinee(ImportatoreGTFS& imp) : importatore(imp) {}

protected:
    void preparaColonne() override
    {
        iCodice    = colonna("route_id");
        iTipo      = colonna("route_type");
        iNomeBreve = colonnaFacoltativa("route_short_name");
        iNomeLungo = colonnaFacoltativa("route_long_name");
    }

    void elaboraRiga(const std::vector<std::string>& c) override
    {
        std::string nome = campo(c, iNomeBreve);
        if (nome.empty())
            nome = campo(c, iNomeLungo);
        if (nome.empty())
            nome = campo(c, iCodice);
        importatore.lineaLetta(campo(c, iCodice), nome, convertiTipo(std::stoi(campo(c, iTipo))));
    }

private:
    ImportatoreGTFS& importatore;
    std::size_t iCodice, iTipo, iNomeBreve, iNomeLungo;

    static TipoMezzo convertiTipo(int t)
    {
        if (t == 0) return TipoMezzo::Tram;
        if (t == 1)  return TipoMezzo::Metro;
        if (t == 2)  return TipoMezzo::Treno;
        if (t == 3)  return TipoMezzo::Bus;
		if(t==5) return TipoMezzo::Funivia;
        throw ErroreImportazione("route_type non gestito: " + std::to_string(t));
    }
};
#endif
