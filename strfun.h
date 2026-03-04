/**@file */
#ifndef STRFUN_H
#define STRFUN_H
#pragma once
#include <iostream>
#include <string>
#include <cstdio>
#include <fstream>
#include <stack>
#include <cstdlib>
#include <cctype>
#include <cmath>
#include <map>
/** @struct parametry
* Struktura danych.
* @var parametry::wejscie
* Nazwa pliku wejsciowego.
* @var parametry::wyjscie
* Nazwa pliku wyjsciowego.
* @var parametry::ZJakiego
* Poczatkowy system liczbowy.
* @var parametry::NaJaki
* Koncowy system liczbowy.
*/
struct parametry {
	std::string wejscie;
	std::string wyjscie;
	int ZJakiego = 10;
	int NaJaki = 10;
};
/** @struct pamiec
* Struktura danych.
* @var pamiec::pamiecPoKonwersji
* Zmieniona pamiec po konwersji.
* @var pamiec::pamiecPoObliczeniach
* Pamiec po obliczeniach.
*/
struct pamiec {
	std::map <std::string, std::string> pamiecPoKonwersji;
	std::map <std::string, double> pamiecPoObliczeniach;
};
/** @struct kontenery
* Struktura danych.
* @var kontenery::liczby
* Stos z liczbami.
* @var kontenery::znaki
* Stos ze znakami.
*/
struct kontenery {
	std::stack <double> liczby; 
	std::stack <char> znaki;
};
/**Funkcja wypisujaca opis: jak otworzyc plik i podac mu dobre argumenty.
@param tablica argumentow maina
@return nie zwraca nic.
*/
void jak_uzyc(char** argv);
/**Funkcja sprawdzajaca czy dany znak jest operatorem.
@param znak c, brany z pliku wejsciowego
@return true, jesli jest operatorem, jesli nie to false.
*/
bool CzyOperator(char c);
/**Funkcja przypisujaca argumenty maina do danych parametrow.
@param liczba argumentow maina
@param tablica argumentow maina
@param struktura Parametry
@return true jesli dziala , false jesli nie.
*/
bool czytaj_parametry(int argc, char** argv, parametry & Parametry);
/**Funkcja wypisujaca z pliku wyjsciowego dzialania, nastepnie rozwiazane dzialania przypisuje do mapy.
@param struktura Parametry, uzywamy nazwe pliku wejsciowego
@param struktura Pamiec, przechowyjaca wczesniejsze dzialania w postaci map
@return std::map <std::string, double> mapa, rozwiazanych dzialan.
*/
std::map<std::string, double> przypisuj(parametry & Parametry, pamiec & Pamiec);
/**Funkcja okreslajaca jak wazne jest dany operator w dzialaniu.
@param znak oper, bedacy podanym operatorem
@return liczbe, reprezentujaca waznosc w kolejnosci wykonywania dzialan.
*/
int kolejnoscdzialan(char oper);
/**Funkcja najpierw konwertuje dzialania na system ONP, nastepnie je oblicza.
@param ciag_znakow s, bedacy dzialaniem do rozwiazania
@param struktura Parametry, uzywamy zmiennej zJakiego do pierwszej konwersji
@param struktura Pamiec, przeszukuje w niej czy dany M juz byl w pamieci
@return liczbe, bedaca wynikiem dzialania.
*/
double obliczaj(std::string s, pamiec& Pamiec, parametry& Parametry);
/**Funkcja konwertujaca podany ciag znakow, na liczbe w innym systemie liczbowym.
@param ciag_znakow lic, przeznaczony do konwersji
@param struktura Parametry, uzywamy zmiennej z jakiego systemu jest to konwersja
@return liczba po konwesji.
*/
double konwersjaFirst(const std::string& lic, parametry& Parametry);
/**Funkcja konwertujaca podana liczbe na ciag znakow reprezentujacy ta liczbe w inynm systemie liczbowym.
@param double liczba, co nalezy zakonwertowac na inny system liczbowy
@param struktura Parametry, pobieramy z niego na jaki system liczbowy ma byc przekonwertowany
@return ciag_znakow, bedacy liczba po konwesji.
*/
std::string konwersjaSecond(double liczbadzies, parametry& Parametry);
/**Funkcja zapisujaca mape w pliku wyjsciowym.
@param: struktura Parametry, uzywamy nazwy pliku wyjsciowego
@param: mapa pamiec, bedaca wynikiem naszych dzialan
@return 0 jesli wszystko przebieglo pomysle, 1 jesli wystapil blad.
*/
double zapisuj(parametry & Parametry, std::map <std::string, std::string> pamiec);
#endif