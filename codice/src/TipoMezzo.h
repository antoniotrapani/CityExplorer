#ifndef TIPO_MEZZO_H
#define TIPO_MEZZO_H

#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

enum class TipoMezzo	
{
	Bus,
	Tram,
	Metro,
    Funivia

};

inline std::string nomeMezzo(TipoMezzo m)
{
    switch (m)
    {
    case TipoMezzo::Bus:   return "Bus";
    case TipoMezzo::Tram:  return "Tram";
    case TipoMezzo::Metro: return "Metro";
    case TipoMezzo::Funivia:return "Funivia";
    }
    return "Mezzo";
}
#endif
