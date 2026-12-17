#include "ImportatoreGTFS.h"

//metodi per i lettori
void ImportatoreGTFS::calendarioLetto(const std::string& codice, const std::array<bool, 7>& giorni, const Data& inizio, const Data& fine)
{
    reteTmp->creaCalendarioGTFS(codice, giorni, inizio, fine);
    info.numCalendari++;
}
void ImportatoreGTFS::corsaLetta(const std::string& codiceCorsa, const std::string& codiceLinea,const std::string& codiceCalendario, const std::string& direzione)
{
    bool res = corse.emplace(codiceCorsa, DatiCorsa{codiceLinea, codiceCalendario, direzione}).second;
    if(!res)
        throw ErroreImportazione("trip_id duplicato: " + codiceCorsa);
}
void ImportatoreGTFS::lineaLetta(const std::string& codice, const std::string& nome, TipoMezzo mezzo)
{
    reteTmp->creaLineaGTFS(codice, nome, mezzo);
    info.numLinee++;
}
void ImportatoreGTFS::passaggioLetto(const std::string& codiceCorsa, int sequenza, const std::string& codiceFermata, Orario arrivo, Orario partenza)
{
    passaggi[codiceCorsa].push_back(DatiPassaggio{sequenza, codiceFermata, arrivo, partenza});  
}
void ImportatoreGTFS::fermataLetta(const std::string& codice, const std::string& nome, const Posizione& pos)
{
    reteTmp->creaFermataGTFS(codice, nome, pos);
}
void ImportatoreGTFS::eccezioneLetta(const std::string& codiceCalendario, const Data& data, bool attivo)
{
    if(!reteTmp->checkCalendario(codiceCalendario))
    {
        std::array<bool, 7> maiAttivo{};
        reteTmp->creaCalendarioGTFS(codiceCalendario, maiAttivo, Data(), Data());
        info.numCalendari++;
    }
    reteTmp->aggiungiEccezioneCalendarioGTFS(codiceCalendario, data, attivo);

}
void ImportatoreGTFS::passaggioScartato(const std::string& codiceCorsa)
{
    corseProblematiche.insert(codiceCorsa);
}
//fine metodi lettori

