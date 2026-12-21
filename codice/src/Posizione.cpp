#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "Posizione.h"


Posizione::Posizione(double lat, double lon){
    Posizione::latitudine=lat;
    Posizione::longitudine=lon;
}

const double Posizione::getLatitudine()const{
    return latitudine;
}


const double Posizione::getLongitudine()const{
    return longitudine;
}

double Posizione::calcolaDistanza(const Posizione & pos){
    //uso la formula di haversine
    constexpr double R=6371000.0;
    constexpr double GRADI_A_RADIANTI= 3.1415926535897/180.0;
    double lat1= latitudine*GRADI_A_RADIANTI;
    double lat2= pos.latitudine*GRADI_A_RADIANTI;
    double lon1= longitudine*GRADI_A_RADIANTI;
    double lon2=pos.longitudine*GRADI_A_RADIANTI;

    double deltaLat= lat2-lat1;
    double deltaLon= lon2-lon1;

    double a= std::sin(deltaLat/2)* std::sin(deltaLat/2) +std::cos(lat1)*std::cos(lat2) * std::sin(deltaLon/2)* std::sin(deltaLon/2);
    return 2*R* std::asin(std::sqrt(a));
}

int Posizione::distanzaMinuti(const Posizione & pos){
    double distanza=calcolaDistanza(pos);
    int ris =static_cast<int>(std::ceil(distanza/_VELOCITA_CAMMINATA));

    if(ris<1){
        ris=1;
    }
    return ris;
}

