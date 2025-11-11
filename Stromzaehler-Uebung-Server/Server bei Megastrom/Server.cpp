#include "Server.h"
#include "ABI-Socket/Socket.hpp"

static const unsigned char SOH = 0x01;
static const unsigned char STX = 0x02;
static const unsigned char ETX = 0x03;

Server::Server(int port)
{
	serverSocket = new ServerSocket(port);
	
}

Server::~Server(void)
{
	delete serverSocket;
	delete arbeitsSocket;
}

Kunde* Server::findeKunde(int kdNr)
{
	for (Kunde* k : kunden) 
	{
		if (k->getKdNr() == kdNr) return k;
	}
	return nullptr;
}


void Server::empfangeVomController()
{
	while (true)
	{
		cout << "------------- Server Verbindung ------------- " << endl;
		cout << "Warte auf eine Clientanfrage mit accept() - blockierent!" << endl;
	


		arbeitsSocket = serverSocket->accept(); // Fragen wieso arbeitsSocket bereichts existiert und ob er dann immer neu belegt wird  durch diese Zeile
	
		cout << "Test 1 " << endl;
		cout << arbeitsSocket;


		cout << "Erfolgreiche Clientanfrage! Warte mit readLine() - blockierent!" << endl;
	
		string erhalten = arbeitsSocket->readLine();


		// To Do
		string text = "";
		cout << "Empfangen von Controller: " << erhalten << endl;

		if (erhalten.front() != STX)
		{
			cout << "Kein STX am Anfang der Nachricht" << endl;
			break;
		}
		
		if (erhalten.back() != ETX)
		{
			cout << "Kein ETX am Ende der Nachricht" << endl;
			break;
		}

		erhalten = erhalten.substr(2, erhalten.size() - 4); //Schließt STX mit ; und ; mit ETX aus

		cout << "Erhalten nach abschneiden von stx etx: " << erhalten << endl;

		erhalten = erhalten.substr(6, erhalten.size() - 2);

		cout << "Erhalten nach abschneiden von Befehl: " << erhalten << endl;

		string kdnr = erhalten.substr(0, 4);

		int rKdNr = stoi(kdnr);

		cout << "Als String: " << kdnr << endl;
		cout << "Als Int: " << rKdNr << endl;

		erhalten = erhalten.substr(5, erhalten.size() - 2);

		cout << "Erhalten aktuell: " << erhalten << endl;

		int rTag = stoi(erhalten.substr(0, 2));
		cout << "Tag: " << rTag << endl;

		erhalten = erhalten.substr(3, erhalten.size() - 2);

		cout << "Erhalten aktuell: " << erhalten << endl;

		string stromWerte = erhalten.substr(0, 49);
		int werte[24] = { };

		int count = 0;

		string temp = "";

		for (char c : stromWerte) 
		{

			if (c >= '0' && c <= '9') 
			{
				temp += c; // Ziffer ansammeln
			}
			else if (c == ';') 
			{
				if (!temp.empty()) 
				{
					werte[count] = stoi(temp); // ganze Zahl speichern
					count++;
					temp = ""; // Zwischenspeicher leeren
				}

				if (count == 24) {
					cout << "Alle Werte eingelesen" << endl;
					break;
				}
			}
		}
		

		cout << "Werte: ";

		for (int i = 0; i < 24; i++)
		{
			cout << werte[i];
		}

		cout << endl;

		Kunde* derKunde = this->findeKunde(rKdNr);

		cout << "Adresse des Kunden: " << derKunde << endl;

		derKunde->eintragenVerbauch(rTag, werte);

		cout << "Test Ende" << endl;

		arbeitsSocket->close();



		// To Do

	}
	
}

void Server::addKunden(Kunde* k)
{
	kunden.push_back(k);
}

