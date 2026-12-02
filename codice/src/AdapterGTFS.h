#ifndef ADAPTER_G_T_F_S_H
#define ADAPTER_G_T_F_S_H

#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <assert.h>

#include "String.h"
#include "Array.h"
#include "LettoreFileGTFS.h"
#include "ControllerRete.h"

class AdapterGTFS
{
private:
	String -cartella;

	Array<LettoreFileGTFS> -lettori;


public:
	void AdapterGTFS(String cartella);

	ControllerRete importaRete();

};
#endif
