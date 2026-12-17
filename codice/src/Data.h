#pragma once
#include <string>
#include <ostream>
#include <functional>

//FATTO CON IA Claude Opus 5.5

enum class GiornoSettimana { Lunedi, Martedi, Mercoledi, Giovedi, Venerdi, Sabato, Domenica };

class Data {
public:
    // --- Costruzione ---
    Data();
    Data(int anno, int mese, int giorno);              // lancia std::invalid_argument se non esiste
    static Data daStringaGTFS(const std::string& s);   // "20261208"
    static Data oggi();

    // --- Lettura ---
    int anno() const;
    int mese() const;
    int giorno() const;
    GiornoSettimana giornoSettimana() const;

    // --- Aritmetica (restituiscono una nuova Data) ---
    Data operator+(int giorni) const { return Data(seriale_ + giorni); }
    Data operator-(int giorni) const { return Data(seriale_ - giorni); }
    int  operator-(const Data& altra) const { return static_cast<int>(seriale_ - altra.seriale_); }
    Data successivo() const { return *this + 1; }

    // --- Confronto ---
    bool operator==(const Data& o) const { return seriale_ == o.seriale_; }
    bool operator!=(const Data& o) const { return seriale_ != o.seriale_; }
    bool operator< (const Data& o) const { return seriale_ <  o.seriale_; }
    bool operator<=(const Data& o) const { return seriale_ <= o.seriale_; }
    bool operator> (const Data& o) const { return seriale_ >  o.seriale_; }
    bool operator>=(const Data& o) const { return seriale_ >= o.seriale_; }

    // --- Stampa ---
    std::string toString() const;       // "08/12/2026"
    std::string toStringGTFS() const;   // "20261208"

    // --- Utilità statiche ---
    static bool isBisestile(int anno);
    static int  giorniNelMese(int anno, int mese);
    static bool isValida(int anno, int mese, int giorno);

    long seriale() const { return seriale_; }

private:
    explicit Data(long seriale) : seriale_(seriale) {}
    static long daCivile(int a, int m, int g);
    static void aCivile(long z, int& a, int& m, int& g);

    long seriale_;   // giorni dal 1970-01-01
};

std::ostream& operator<<(std::ostream& os, const Data& d);

// per usarla come chiave di unordered_map
namespace std {
    template<> struct hash<Data> {
        size_t operator()(const Data& d) const noexcept { return std::hash<long>{}(d.seriale()); }
    };
}