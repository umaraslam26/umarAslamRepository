//inizio
#include<iostream>
#include<vector>
#include<string>
#include<fstream>
#include<cstdlib>
#include<ctime>
#include<algorithm>
#include<chrono>
#include <random>

using namespace std;

int main(){

	int scelta, pos;
	vector<string> movies;
	int indice;
	
	// Benvenuto
	cout << "Benvenuto al cinema" << endl;
	
	// Biglietteria
	
	ifstream file("film.txt");
    
	vector<string> titoli;
	string riga;
	
	while(getline(file, riga)){
		if(!riga.empty()){
			titoli.push_back(riga); // prende le righe dal file "film.txt" e lo mette nel vettore titoli	
		}
	}
	
	file.close();
	
	unsigned seed = chrono::system_clock::now().time_since_epoch().count(); // creazione del seme per il shuffle diverso ogni volta che avviamo il programma
	default_random_engine motore(seed); 

	shuffle(titoli.begin(), titoli.end(), motore);
	srand(time(0));
	
	// Salvo 10 elementi nel vettore movies come se solo quei 10 fossero disponibili al momento
	for (int i=0;i<10;i++){
		movies.push_back(titoli[i]); 
	}
	
	// stampo di soli titoli nelle righe per far vedere all'utente
	for (int i=0;i<10;i++){
		size_t pos = movies[i].find("|");
		string titolo = movies[i].substr(0, pos);
		cout << i+1 << ". " << titolo << endl;
	}


	// creazione sala, per farla vedere all'utente e scegliere il proprio posto
	const int righe=10;
	const int colonne=15;
	char posti[righe][colonne];
	
	//conteggio posti disponibili
	int pOccupati=0;

	srand(time(NULL));

	for (int i=0;i<righe;i++){
		for (int j=0;j<colonne;j++){
			int casuale=rand()%100;

			if(casuale<30){
				posti[i][j] = 'X';
				pOccupati++;
			} else {
				posti[i][j] = 'O';
			}
		}
	}
	
	//Posti disponibili ovvero quelli con la "O"
	int pDisponibili=righe*colonne-pOccupati;
	
	
	//scelta film e descrizione e conferma
	char conf;
	do {
		do{
			cout << "\n";
			cout << "Che film vuoi guardare? ";
			cin >> scelta;
		}while(scelta<0 || scelta>10);
		
		string riga = movies[scelta-1];
		size_t pos = riga.find("|");
		string descrizione = riga.substr(pos+1);

		cout << "\n";
		cout << "Trama: " << descrizione << endl;  
		cout << "\n";
		cout << "Conferma scelta (s/n): ";
		cin >> conf;
		cout << "\n";
		
		if (conf == 'n'){
			continue;
		} else if (conf == 's'){
			break;
		}
	} while(conf != 's');
	
	
	//numero individui
	int persone;
	do {
		cout << "Posti disponibili: " << pDisponibili << endl;
		cout << "Quante persone ci sono: ";
		cin >> persone;
		cout << "\n";
		if (persone>pDisponibili){
			cout << "Ci sono " << pDisponibili << "posti disponibili.";
		}
	} while (persone<0||persone>pDisponibili);
	
	// prezzo
	int prezzo=rand()%8+5;
	cout << "Prezzo per persona: " << prezzo << " euro" << endl;
	cout << "\n";


	//stampo della sala così l'utente può vedere e scegliere tra i posti disponibili scegliendo la riga e la colonna
	cout << "   ";
	for (int i=0;i<colonne;i++){
		if(i+1<10){
			cout << "  " << i+1;
		} else{
			cout << " " << i+1;
		}
	}

	cout << "\n\n";

	for(int i=0;i<righe;i++){
		if (i+1<righe){
			cout << i+1 << "  ";	
		} else{
			cout << i+1 << " "; 
		}

		for (int j=0;j<colonne;j++){
			if (posti[i][j]=='X'){
				cout << "  \033[31mX\033[0m"; // per colorare i posti occupati di rosso 'X'
			} else {
				cout << "  " << posti[i][j];	
			}
		}
		cout << "\n";
	}
	
	cout << "\n";
	
	// rilievo e scelta posti per tutte le persone
	int rPosto[persone]; // questo salva la riga delle persone 
	int cPosto[persone]; // questo salva la colonna delle persone 
						 // quindi una posizione sarebbe pos = posti[rPosto[0]-1][cPosto[0]-1]
	

	for (int i=0;i<persone;i++){
		bool pValido=false; // per verificare se un posto è disponibile o no
		do {
			cout << "Scegli il posto " << i+1 << " (digita la riga 1-10 e la colonna 1-15): ";
			cin >> rPosto[i] >> cPosto[i];
			
			if ((rPosto[i]<1 || rPosto[i]>10) || (cPosto[i]<1 || cPosto[i]>15)){
	 	    	cout << "Posto non esistente. " << endl;
	 	    	cout << "\n";
		  	}
		  	else if (posti[rPosto[i]-1][cPosto[i]-1]=='X' || posti[rPosto[i]-1][cPosto[i]-1]=='P'){
		  		cout << "Posto gia occupato, scegli un altro." << endl;
		  		cout << "\n";
			} else {
				posti[rPosto[i]-1][cPosto[i]-1]='P';
				cout << "Posto " << i+1 << " salvato" << endl;
				cout << "\n";
				pValido=true; // se il posto viene occupato, questo diventa vero
			}
		} while (!pValido);
	}
	
	
	// popcorn
	int totale=0;
	int prezzoPopcorn[3] = {5, 8, 12};
	int scelta1;
	char size[3] = {'S', 'M', 'L'};
	
	cout << "Menu Popcorn" << endl;
	for (int i=0;i<3;i++){
		cout << i+1 << ". Popcorn " << size[i] << ": " << prezzoPopcorn[i] << " euro" << endl;
	}
	
	cout << "\n";
	
	do {
		cout << "Che popcorn scegli(0 per nessuno): ";
		cin >> scelta1;
	} while(scelta1<0 || scelta1>3);
	
	if (scelta1==0){
		totale+=0;
	} else{
		totale+=prezzoPopcorn[scelta1-1];
	}

	cout << "\n";
	
	// pagamento 
	char pagamento;
	int prezzoTot= prezzo*persone+totale;
	cout << "Totale biglietti: " << prezzo*persone << endl;
	cout << "Totale: " << prezzo*persone + totale << endl;
	cout << "Pagato(s/n): ";
	cin >> pagamento;
	
	
	//determinazione sala e orario
	int ora=rand()%16+8;
	int min=rand()%60;
	int sala=rand()%30 +1;
	
	//Conferma pagamento
	if(pagamento=='s'){
		// stampo sala con i posti cambiati
		cout << "   ";
		for (int i=0;i<colonne;i++){
			if(i+1<10){
				cout << "  " << i+1;
			} else{
				cout << " " << i+1;
			}
		}
	
		cout << "\n\n";
	
		for(int i=0;i<righe;i++){
			if (i+1<righe){
				cout << i+1 << "  ";	
			} else{
				cout << i+1 << " "; 
			}
	
			for (int j=0;j<colonne;j++){
				if (posti[i][j]=='X'){
					cout << "  \033[31mX\033[0m"; // posti occupati
				} else if (posti[i][j]=='P'){
				    cout << "  \033[33mX\033[0m"; // posti prenotati in giallo	
				}
				else {
					cout << "  " << posti[i][j];	
				}
			}
			cout << "\n";
		}
		
		cout << "\n";
		cout << "Prenotazione Salvata con successo";
		cout << "\n";
		
		// stampo orario e sala a random
		cout << "Orario: " << ora << ":";
		if (min<10){
			cout << "0";
		} 
		cout << min << endl;
		cout << "Sala: " << sala;
		//archivio tutte le informazioni in un file
		// titolo | persone | prezzo/persona | spesa totale | orario | sala
		size_t pos1 = movies[scelta-1].find("|");
		string titolo1 = movies[scelta-1].substr(0, pos1);
		ofstream fileArchivio("archivio.txt", ios::app); // èer non avere il file troncato ogni volta
		if (fileArchivio.is_open()){
		fileArchivio << titolo1 << "|" << "Persone: " << persone << "|" << "Costo biglietto: " << prezzo << "|" << "Spesa totale: " << prezzo*persone+totale << "|" << "Ora: " << ora << ":";
		if (min<10){
			fileArchivio << "0";
		} 
		fileArchivio << min << "|" << "Sala: " << sala << endl;
		
		fileArchivio.close();	
		
		// salvo prezzi per poi calcolare l'incasso
		ofstream pFile("prezzi.txt", ios::app);
		if(pFile.is_open()){
			pFile << prezzo << endl;
		}
		pFile.close();
		
		}
	} else { // se utente non paga o sceglie di non pagare, il programma si interrompe
		cout << "Prenotazione annullata" << endl;
		cout << "Arrivederci.";
	}
	
	
	return 0;
	//fine
	//arrivederci prof
}