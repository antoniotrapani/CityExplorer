#ifndef LETTOREFILEGTFS_H
#define LETTOREFILEGTFS_H

#include <cstddef>
#include <string>
#include <unordered_map>
#include <vector>

// Template Method: l'algoritmo di lettura di un file GTFS è fisso (leggi),
// le sottoclassi definiscono solo i passi che cambiano da file a file:
// - preparaColonne: quali colonne servono (e se sono obbligatorie);
// - elaboraRiga:    cosa fare con ogni riga di dati.
class LettoreFileGTFS
{
public:
    virtual ~LettoreFileGTFS() = default;

    // Il metodo template. Non è virtuale: l'algoritmo non si ridefinisce.
    // Lancia ErroreImportazione se il file non si apre o manca una colonna obbligatoria.
    // Gli errori su una singola riga non interrompono la lettura: la riga viene scartata.
    void leggi(const std::string& percorsoFile);

    std::size_t getRigheLette() const { return righeLette; }
    std::size_t getRigheScartate() const { return righeScartate; }
    const std::vector<std::string>& getAvvisi() const { return avvisi; }

protected:
    // Passi variabili, implementati dalle sottoclassi
    virtual void preparaColonne() = 0;
    virtual void elaboraRiga(const std::vector<std::string>& campi) = 0;

    // Indice di una colonna obbligatoria: lancia ErroreImportazione se manca.
    std::size_t colonna(const std::string& nome) const;

    // Indice di una colonna facoltativa: NESSUNA_COLONNA se manca.
    std::size_t colonnaFacoltativa(const std::string& nome) const;

    // Valore di un campo. Restituisce una stringa vuota se la colonna è
    // NESSUNA_COLONNA o se la riga è più corta (alcuni feed omettono i campi vuoti finali).
    static const std::string& campo(const std::vector<std::string>& campi, std::size_t indice);

    static constexpr std::size_t NESSUNA_COLONNA = static_cast<std::size_t>(-1);

private:
    static constexpr std::size_t MAX_AVVISI = 20;   // oltre, si contano soltanto

    std::string nomeFile;                                   // per i messaggi
    std::unordered_map<std::string, std::size_t> colonne;   // nome colonna → indice
    std::size_t righeLette = 0;
    std::size_t righeScartate = 0;

	//questo serve da log per eventuali errori che ci sono
    std::vector<std::string> avvisi;

    void leggiIntestazione(std::string riga);
    void scartaRiga(std::size_t numeroRiga, const std::string& motivo);
};

#endif