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
        explicit OrariNonValidi(): eccezioneSistema("Tempi di percorrenza non validi"){};
};

class ErroreLogico: public eccezioneSistema
{
    public:
        explicit ErroreLogico(const std::string& msg):eccezioneSistema("Errore logico:"+msg){};
};

#endif