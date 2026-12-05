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

#endif