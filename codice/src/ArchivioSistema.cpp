#include"ArchivioSistema.h"


// il file ha per ogni riga in ordine nome; categoria; latitudine; longitudine entrambe scritte in double
void ArchivioSistema::importaLuoghi(const std::string & nomeCartella,Btree<std::string,Luogo>& luoghi){
    std::string nome= (nomeCartella+"/luoghi");
    std::ifstream f(nome);
    if(!f){
        throw ErroreImportazione("Impossibile aprire il file dei luoghi"+ nome);
    }
    std::string buffer;
    while(std::getline(f,buffer)){
        std::size_t i,j;
        std::string nome,categoria,lat,lon;


        i=buffer.find(';');

        if(i== std::string::npos){
            throw ErroreImportazione("file dei luoghi ha una riga non conforme");
        }

        nome=buffer.substr(0,i);

        j=buffer.find(';',i);

        if(j== std::string::npos){
            throw ErroreImportazione("file dei luoghi ha una riga non conforme");
        }

        categoria=buffer.substr(i,j);

        i=buffer.find(';',j);

        if(i== std::string::npos){
            throw ErroreImportazione("file dei luoghi ha una riga non conforme");
        }

        lat=buffer.substr(i,j);

        j=buffer.find(';',i);

        if(j== std::string::npos){
            throw ErroreImportazione("file dei luoghi ha una riga non conforme");
        }

        lon=buffer.substr(i,j);

        Posizione p(std::stod(lat),std::stod(lon));
        luoghi.inserisci(std::make_unique<Luogo>(p,nome,categoria),nome);
    }



}

//il formato è nome;cognome;email;password(hash)
void ArchivioSistema::importaUtenti(const std::string& nomeCartella,Btree<std::string,Utente>& utenti){
std::string nome= (nomeCartella+"/utenti");
    std::ifstream f(nome);
    if(!f){
        throw ErroreImportazione("Impossibile aprire il file degli utenti"+ nome);
    }
    std::string buffer;
    while(std::getline(f,buffer)){
        std::size_t i,j;
        std::string nome,cognome,email,password,isAmm;


        i=buffer.find(';');

        if(i== std::string::npos){
            throw ErroreImportazione("file degli utenti ha una riga non conforme");
        }

        nome=buffer.substr(0,i);

        j=buffer.find(';',i);

        if(j== std::string::npos){
            throw ErroreImportazione("file degli utenti ha una riga non conforme");
        }

        cognome=buffer.substr(i,j);

        i=buffer.find(';',j);

        if(i== std::string::npos){
            throw ErroreImportazione("file degli utenti ha una riga non conforme");
        }

        email=buffer.substr(i,j);

        j=buffer.find(';',i);

        if(j== std::string::npos){
            throw ErroreImportazione("file degli utenti ha una riga non conforme");
        }

        password=buffer.substr(i,j);


        i=buffer.find(';',j);

        if(i== std::string::npos){
            throw ErroreImportazione("file degli utenti ha una riga non conforme");
        }
        isAmm=buffer.substr(j,i);


        if(std::stoi(isAmm)==1){
            utenti.inserisci(std::make_unique<Amministratore>(nome,cognome,email,password),email);    
        }

        utenti.inserisci(std::make_unique<UtenteRegistrato>(nome,cognome,email,password),email);
    }

}

void ArchivioSistema::salvaUtente(const std::string& nomeCartella,const UtenteRegistrato* u){
    std::string nome= (nomeCartella+"/utenti");
    std::ofstream f(nome,std::ios::app);
    if(!f){
        throw ErroreImportazione("Impossibile aprire il file degli utenti"+ nome);
    }
    bool isAmm= u->verificaAmministratore();
    int amm;
    if(isAmm==true){
        amm=1;
    }
    else
        amm=0;

    f<<u->getNome()<<";"<<u->getCognome()<<";"<<u->getEmail()<<";"<<u->getPasswordHash()<<";"<<amm;


}