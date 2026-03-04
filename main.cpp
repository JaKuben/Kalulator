/**@file */
#include "strfun.h"

int main(int argc, char **argv) {
	parametry Parametry;
	pamiec Pamiec;
	if (czytaj_parametry(argc, argv, Parametry) == false) {
		return 1;
	}
	Pamiec.pamiecPoObliczeniach = przypisuj(Parametry,Pamiec);
	for (const auto& para : Pamiec.pamiecPoObliczeniach) {
		Pamiec.pamiecPoKonwersji[para.first] = konwersjaSecond(para.second,Parametry);
	}
	zapisuj(Parametry,Pamiec.pamiecPoKonwersji);
	return 0;

}
