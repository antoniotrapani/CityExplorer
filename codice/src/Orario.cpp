#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>
#include <iomanip>
#include <sstream>

#include "Orario.h"

Orario::Orario(const std::string& orario){

     int ore=std::stoi(orario.substr(0,2));
     int minuti=std::stoi(orario.substr(3,2));
     Orario::minutiDaMezzanotte= ore*60+minuti;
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

