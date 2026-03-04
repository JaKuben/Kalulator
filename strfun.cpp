/**@file */
#include "strfun.h"

void jak_uzyc(char** argv) {
	std::cout << "Aby uzyc program - kolejnosc parametrow obojetna, choc obecnosc ich obowiazkowa: " << argv[0] << " -i 'wejscie.txt' -o 'wyjscie.txt' -s 5 -S 16 ";
}

bool czytaj_parametry(int argc, char** argv, parametry& Parametry) {
	bool sprawdz1 = false;
	bool sprawdz2 = false;
	for (int i = 0; i < argc - 1; i++) {
		std::string parametr(argv[i]);

		if (parametr == "-i") {
			std::string parametr_nastepny(argv[i + 1]);
			Parametry.wejscie = parametr_nastepny;
			sprawdz1 = true;
		}
		else if (parametr == "-o") {
			std::string parametr_nastepny(argv[i + 1]);
			Parametry.wyjscie = parametr_nastepny;
			sprawdz2 = true;
		}
		else if (parametr == "-s") {
			std::string parametr_nastepny(argv[i + 1]);
			Parametry.ZJakiego = stoi(parametr_nastepny);
		}
		else if (parametr == "-S") {
			std::string parametr_nastepny(argv[i + 1]);
			Parametry.NaJaki = stoi(parametr_nastepny);
		}
	}
	if (sprawdz1 == false || sprawdz2 == false) {
		std::cout << "Nie podano poprawnych argumentow\n";
		jak_uzyc(argv);
		return false;
	}
	return true;
}

std::map <std::string, double> przypisuj(parametry &Parametry, pamiec& Pamiec) {
	std::ifstream plik(Parametry.wejscie);

	if (plik.is_open()) {
		std::string linia;
		while (std::getline(plik, linia)) {
			std::string x;
			for (char z : linia) {
				if (!std::isspace(z)) {
					x += z;
				}
			}
			std::string nrpamieci;
			std::string wart;
			size_t pozycjaznaku = x.find('=');
			if (pozycjaznaku != std::string::npos) {
				nrpamieci = x.substr(0, pozycjaznaku);
				wart = x.substr(pozycjaznaku + 1);
				Pamiec.pamiecPoObliczeniach[nrpamieci] = obliczaj(wart, Pamiec,Parametry);
			}
		}
		plik.close();
	}
	return Pamiec.pamiecPoObliczeniach;
}

double konwersjaFirst(const std::string& lic, parametry & Parametry) {
    double wynik = 0.0;
    int dlg = static_cast<int>(lic.size());

    for (int i = 0; i < dlg; ++i) {
        char znak = lic[i];
        int wart = (isdigit(znak) ? znak - '0' : toupper(znak) - 'A' + 10);

        wynik += wart * pow(Parametry.ZJakiego, dlg - i - 1);
    }

    return wynik;
}

std::string konwersjaSecond(double liczbadzies,parametry & Parametry) {
    std::string wynik;
    int czesccalk = static_cast<int>(liczbadzies);
    double poprzecinku = liczbadzies - czesccalk;

    while (czesccalk > 0) {
        int tymcz = czesccalk % Parametry.NaJaki;
        wynik.insert(wynik.begin(), (tymcz < 10) ? tymcz + '0' : tymcz - 10 + 'A');
        czesccalk /= Parametry.NaJaki;
    }

    wynik.push_back('.');

    for (int i = 0; i < 2; ++i) {
        poprzecinku *= Parametry.NaJaki;
        int temp = static_cast<int>(poprzecinku);
        wynik.push_back((temp < 10) ? temp + '0' : temp - 10 + 'A');
        poprzecinku -= temp;
    }

    return wynik;
}

bool CzyOperator(char c)
{
	if (c == '/' or c == '*' or c == '+' or c == '-' or c == '^' or c == '(' or c == ')')
		return true;
	return false;
}

int kolejnoscdzialan(char c) {
    if (c == '-' or c == '+')
        return 0;
    if (c == '/' or c == '*')
        return 1;
    if (c == '^')
        return 2;
}

double obliczaj(std::string s, pamiec& Pamiec,parametry & Parametry) {
    kontenery zmienionewyrazenie;
    std::stack <char> operatory;
    std::string go;

    for (int i = 0; i < s.size(); i++)
    {
        
       if (s[i] == 'M' && !Pamiec.pamiecPoObliczeniach.empty()) {
            go.clear();
            go = s[i];
            i++;
            go += s[i];
            zmienionewyrazenie.liczby.push(Pamiec.pamiecPoObliczeniach.find(go)->second);
            zmienionewyrazenie.znaki.push('&');
        }

        else if (isdigit(s[i]))
        {
            go.clear();
            while (!CzyOperator(s[i]) && i < s.size())
            {
                go += s[i];
                i++;
            }
            i--;
                zmienionewyrazenie.liczby.push(konwersjaFirst(go, Parametry));
                zmienionewyrazenie.znaki.push('&');
        }

        else if (CzyOperator(s[i]))
        {
            if (!operatory.empty())
            {
                if (s[i] == '(')
                    operatory.push(s[i]);
                else if (s[i] == ')')
                {
                    while (operatory.top() != '(') {
                        zmienionewyrazenie.znaki.push(operatory.top());
                        operatory.pop();
                    }
                    operatory.pop();
                }
                else
                {
                    while (!operatory.empty() && operatory.top() != '(' && kolejnoscdzialan(s[i]) <= kolejnoscdzialan(operatory.top())) {
                        zmienionewyrazenie.znaki.push(operatory.top());
                        operatory.pop();
                    }
                    operatory.push(s[i]);
                }
            }
            else
            {
                operatory.push(s[i]);
            }
        }
    }
    
    
    while (!operatory.empty()) {
        zmienionewyrazenie.znaki.push(operatory.top());
        operatory.pop();
    }

    kontenery popustawienie;
    kontenery wartosci;

    while (!zmienionewyrazenie.znaki.empty())
    {
        if (zmienionewyrazenie.znaki.top() != '&')
        {
            popustawienie.znaki.push(zmienionewyrazenie.znaki.top());
            zmienionewyrazenie.znaki.pop();
        }
        else
        {   
            if (!zmienionewyrazenie.liczby.empty()) {
                popustawienie.liczby.push(zmienionewyrazenie.liczby.top());
                popustawienie.znaki.push(zmienionewyrazenie.znaki.top());
                zmienionewyrazenie.liczby.pop();
                zmienionewyrazenie.znaki.pop();
            }
        }
    }

    double a, y;
    while (!popustawienie.znaki.empty())
    {
        if (popustawienie.znaki.top() == '&') {
            wartosci.liczby.push(popustawienie.liczby.top());
            popustawienie.liczby.pop();
            popustawienie.znaki.pop();
        }
        else
        {
            a = wartosci.liczby.top();
            wartosci.liczby.pop();
            y = wartosci.liczby.top();
            wartosci.liczby.pop();
            switch (popustawienie.znaki.top()) {
            case '+':
                wartosci.liczby.push(y + a);
                break;
            case '-':
                wartosci.liczby.push(y - a);
                break;
            case '*':
                wartosci.liczby.push(y * a);
                break;
            case '/':
                if (a == 0) {
                    std::cout << "Nie mozna dzielic przez 0" << std::endl;
                    return 1;
                }
                wartosci.liczby.push(y / a);
                break;
            case '^':
                wartosci.liczby.push(std::pow(y, a));
                break;
            }
           popustawienie.znaki.pop();
        }
    }
        return  wartosci.liczby.top();
}

double zapisuj(parametry & parametry, std::map <std::string, std::string> mem) {
	std::ofstream plik(parametry.wyjscie);
    if (plik.is_open()) {
        for (const auto& para : mem) {
            plik << para.first << "=" << para.second << "\n";
        }
        plik.close();
        return 0;
    }
    else
        std::cout << "Nie udalo sie otworzyc pliku"; 
    return 1;
}