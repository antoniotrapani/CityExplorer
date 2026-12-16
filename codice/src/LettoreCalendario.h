#ifndef LETTORE_CALENDARIO_H
#define LETTORE_CALENDARIO_H

#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>
#include<array>


#include "LettoreFileGTFS.h"
#include "ImportatoreGTFS.h"
#include "Data.h"


class LettoreCalendario: public LettoreFileGTFS{

    private:
        ImportatoreGTFS& importatore;
		std::size_t indiceCodice;
		std::size_t indiceGiorno[7];
		std::size_t indiceInizio;
		std::size_t indiceFine;

    public:
        explicit LettoreCalendario(ImportatoreGTFS& i): importatore(i){};
		~LettoreCalendario()override=default;
	
	protected:
		void preparaColonne()override{
			//mi salvo in che campo sta il codice che mi serve usando l'indice
			indiceCodice= colonna("service_id");
			indiceInizio= colonna("start_date");
			indiceFine= colonna("end_date");

			const char* giorni[7]= {"monday","tuesday","wednesday","thursday","friday","saturday","sunday"};

			for(int i=0;i<7;i++){
				indiceGiorno[i]=colonna(giorni[i]);
			}

		};

		void elaboraRiga(const std::vector<std::string>&c)override{
			std::array<bool,7> giorni;
			for(int i=0;i<7;i++){
				giorni[i]= (campo(c,indiceGiorno[i])=="1");

				importatore.calendarioLetto(campo(c,indiceCodice),giorni,Data::daStringaGTFS(campo(c,indiceInizio)),Data::daStringaGTFS(campo(c,indiceFine)));

			}

		}
		
};
#endif