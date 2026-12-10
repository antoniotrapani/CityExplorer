#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>
#include <iomanip>
#include <sstream>

#include "Orario.h"

Orario::Orario(const std::string& orario)
{
     std::size_t p1 = orario.find(':');
     std::size_t p2= std::string::npos;

     // se p1 è vuoto allora p2 rimane vuoto
     if(!(p1==std::string::npos)){
          orario.find(':',p1+1);
     }

     if (p1 == std::string::npos || p2 == std::string::npos)
          throw OrariNonValidi("Orario non valido: '" + orario + "'");

     int ore, minuti;
     try
     {
          ore    = std::stoi(orario.substr(0, p1));
          minuti = std::stoi(orario.substr(p1 + 1, p2 - p1 - 1));
     }
     catch (const std::exception&)   
     {
          throw OrariNonValidi("Orario non valido: '" + orario + "'");
     }

     if (ore < 0 || minuti < 0 || minuti > 59)
          throw OrariNonValidi("Orario non valido: '" + orario + "'");

    minutiDaMezzanotte = ore * 60 + minuti;   
}


Orario::Orario(int min)
{
     Orario::minutiDaMezzanotte = min;
}

int Orario::operator-(const Orario & altro)const{
     return Orario::minutiDaMezzanotte-altro.getMinuti();
}


int Orario::operator+(const Orario & altro)const{
     return Orario::minutiDaMezzanotte+altro.getMinuti();
}

bool Orario::operator<(const Orario& altro)const{
     return Orario::minutiDaMezzanotte<altro.getMinuti();
}


bool Orario::operator<=(const Orario& altro)const{
     return Orario::minutiDaMezzanotte<=altro.getMinuti();
}


bool Orario::operator>=(const Orario& altro)const{
     return Orario::minutiDaMezzanotte>=altro.getMinuti();
}


bool Orario::operator>(const Orario& altro)const{
     return Orario::minutiDaMezzanotte>altro.getMinuti();
}

std::string Orario::stampaOrario()const{
     // int ore = (minutiDaMezzanotte/60)%24;
     // int minuti = minutiDaMezzanotte % 60;

     // return std::to_string(ore) + ":" + std::to_string(minuti);

     std::ostringstream out;
     out << std::setw(2) << std::setfill('0') << (minutiDaMezzanotte / 60) % 24 << ":"
     << std::setw(2) << std::setfill('0') << minutiDaMezzanotte % 60;
     return out.str();
}

