#include "Data.h"
#include <stdexcept>
#include <ctime>
#include <cstdio>
#include <cctype>



//FATTO CON IA Claude Opus 5.5


Data::Data(int anno, int mese, int giorno) {
    if (!isValida(anno, mese, giorno))
        throw std::invalid_argument("Data inesistente: " + std::to_string(giorno) + "/" +
                                    std::to_string(mese) + "/" + std::to_string(anno));
    seriale_ = daCivile(anno, mese, giorno);
}

Data Data::daStringaGTFS(const std::string& s) {
    if (s.size() != 8) throw std::invalid_argument("Formato data non valido: " + s);
    for (char c : s)
        if (!std::isdigit(static_cast<unsigned char>(c)))
            throw std::invalid_argument("Formato data non valido: " + s);
    return Data(std::stoi(s.substr(0, 4)), std::stoi(s.substr(4, 2)), std::stoi(s.substr(6, 2)));
}

Data Data::oggi() {
    std::time_t t = std::time(nullptr);
    std::tm tm = *std::localtime(&t);
    return Data(tm.tm_year + 1900, tm.tm_mon + 1, tm.tm_mday);
}

int Data::anno()   const { int a, m, g; aCivile(seriale_, a, m, g); return a; }
int Data::mese()   const { int a, m, g; aCivile(seriale_, a, m, g); return m; }
int Data::giorno() const { int a, m, g; aCivile(seriale_, a, m, g); return g; }

GiornoSettimana Data::giornoSettimana() const {
    // il 01/01/1970 era giovedì (indice 3, con lunedì = 0)
    return static_cast<GiornoSettimana>(((seriale_ % 7) + 7 + 3) % 7);
}

std::string Data::toString() const {
    int a, m, g; aCivile(seriale_, a, m, g);
    char buf[11];
    std::snprintf(buf, sizeof buf, "%02d/%02d/%04d", g, m, a);
    return buf;
}

std::string Data::toStringGTFS() const {
    int a, m, g; aCivile(seriale_, a, m, g);
    char buf[9];
    std::snprintf(buf, sizeof buf, "%04d%02d%02d", a, m, g);
    return buf;
}

bool Data::isBisestile(int a) { return (a % 4 == 0 && a % 100 != 0) || a % 400 == 0; }

int Data::giorniNelMese(int a, int m) {
    static const int giorni[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    return (m == 2 && isBisestile(a)) ? 29 : giorni[m - 1];
}

bool Data::isValida(int a, int m, int g) {
    return m >= 1 && m <= 12 && g >= 1 && g <= giorniNelMese(a, m);
}

// Algoritmo di Howard Hinnant (calendario gregoriano)
long Data::daCivile(int a, int m, int g) {
    a -= m <= 2;
    const long era = (a >= 0 ? a : a - 399) / 400;
    const long yoe = a - era * 400;
    const long doy = (153 * (m > 2 ? m - 3 : m + 9) + 2) / 5 + g - 1;
    const long doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    return era * 146097 + doe - 719468;
}

void Data::aCivile(long z, int& a, int& m, int& g) {
    z += 719468;
    const long era = (z >= 0 ? z : z - 146096) / 146097;
    const long doe = z - era * 146097;
    const long yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
    const long doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
    const long mp  = (5 * doy + 2) / 153;
    g = static_cast<int>(doy - (153 * mp + 2) / 5 + 1);
    m = static_cast<int>(mp < 10 ? mp + 3 : mp - 9);
    a = static_cast<int>(yoe + era * 400 + (m <= 2));
}

std::ostream& operator<<(std::ostream& os, const Data& d) { return os << d.toString(); }