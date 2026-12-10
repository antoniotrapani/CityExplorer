#ifndef ECCEZIONI_H
#define ECCEZIONI_H

#include <stdexcept>
#include <string>

class eccezioneSistema :public std::runtime_error{
    public:
    using std::runtime_error::runtime_error;
};

class ElementoGiaPresente : public eccezioneSistema
{
public:
    explicit ElementoGiaPresente(const std::string & messaggio,const std::string& codice): eccezioneSistema(messaggio +codice+" elemento già registrato\n"){}
};


class CredenzialiNonValide : public eccezioneSistema
{
    public :
        explicit CredenzialiNonValide(): eccezioneSistema("utente con credenziali non valide"){};
};

class PercorsoNonValido: public eccezioneSistema
{
    public:
        explicit  PercorsoNonValido(): eccezioneSistema("Un percorso deve avere almeno due fermate!"){};
};

class NonEsiste: public eccezioneSistema
{
    public:
        explicit NonEsiste(const std::string& msg): eccezioneSistema(msg+" non trovato"){};
};

class PermessoNegato: public eccezioneSistema
{
    public: 
        explicit PermessoNegato(): eccezioneSistema("Questa operazione è riservata ad account amministratore"){};
};

class PosizioneNonValida: public eccezioneSistema
{
    public:
        explicit PosizioneNonValida(): eccezioneSistema("\n Posizione non valida"){};
};

class OrariNonValidi: public eccezioneSistema
{
    public:
        explicit OrariNonValidi(const std::string& msg): eccezioneSistema("Tempi di percorrenza non validi: "+msg){};
};

class ErroreLogico: public eccezioneSistema
{
    public:
        explicit ErroreLogico(const std::string& msg):eccezioneSistema("Errore logico:"+msg){};
};

class DatiNonValidi : public eccezioneSistema{
    public:
        explicit DatiNonValidi( const std::string& msg):eccezioneSistema("Errore nei dati in input riguardo"+msg){};
};

class NessunPercorsoTrovato: public eccezioneSistema{
    public:
        explicit NessunPercorsoTrovato(): eccezioneSistema("Errore: non è stato possibile trovare alcun itinerario con i parametri scelti");
};

class ErroreImportazione: public eccezioneSistema{
    public:
        explicit ErroreImportazione(const std::string& msg): eccezioneSistema(msg){};
};

class ElementoNonTrovato: public eccezioneSistema{
    public:
        explicit ElementoNonTrovato(const std::string& msg): eccezioneSistema(msg){};
};


#endif