#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "Orario.h"



int Orario::operator-(const Orario & altro)const{
    return Orario::minutiDaMezzanotte-altro.getMinuti();
}

