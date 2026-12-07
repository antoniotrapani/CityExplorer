#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "Orario.h"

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

