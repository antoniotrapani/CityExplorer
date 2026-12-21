#ifndef ARCHIVIO_SISTEMA_H
#define ARCHIVIO_SISTEMA_H

#include<string>
#include "UtenteRegistrato.h"
#include "Btree.h"
#include "Amministratore.h"

class ArchivioSistema{
    public:
        //dalla cartella il nome del file è sempre lo stesso
        static void importaUtenti(const std::string& nomeCartella,Btree<std::string,UtenteRegistrato>& utenti);
        //dalla cartella il nome del file è sempre lo stesso
        static void importaLuoghi(const std::string& nomeCartella,Btree<std::string,Luogo>& luoghi);
        void salvaUtente(const std::string& nomeCartella,const UtenteRegistrato* u);

    private:
};



#endif