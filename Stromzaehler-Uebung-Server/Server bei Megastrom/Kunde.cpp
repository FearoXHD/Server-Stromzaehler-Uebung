#include "Kunde.h"

using namespace std;

int  Kunde::autonr = 4710;

int Kunde::getKdNr()
{
	return kdNr;
}

Kunde::Kunde(string n)
{
	kdNr = ++autonr;
	name = n;

	for (int i = 0; i < 31; i++)
	{
		for (int j = 0; j < 24; j++)
		{
			this->verbrauchAktuellerMonat[i][j] = 0;
		}
	}
}

Kunde::~Kunde(void)
{
}

void Kunde::eintragenVerbauch(int tag, int* werte)
{

	for (int i = 0; i < 24; i++)
	{
		verbrauchAktuellerMonat[tag][i] = werte[i];
	}
	
	for (int i = 0; i < 31; i++)
	{
		std::cout << "Tag " << i << " : ";

		for (int j = 0; j < 24; j++)
		{
			std::cout << verbrauchAktuellerMonat[i][j] << " ";
		}

		cout << endl;
	}
}

