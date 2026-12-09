#include<iostream>
#include<vector>
#include<string>
#include<fstream>
#include<sstream>
#include<cstdlib>
#include<ctime>
#include<algorithm>
#include<chrono>
#include <random>

using namespace std;

int main(){
	ifstream file("prezzi.txt");
	string riga;
	double incassoTot=0.0;
	double spesa;
	int i=0;
	if (file.is_open()) {
        while (getline(file, riga)) {
            cout << "Spesa " << i+1 << ": " << riga << endl;
            i++;
        }
        file.close();
    } else {
        cout << "Errore: impossibile aprire il file o file non trovato." << endl;
    }
	
	ifstream tfile("prezzi.txt");
	while(tfile >> spesa){
		incassoTot+=spesa;
	}
	
	file.close();
	
	cout << "Incasso totale: " << incassoTot << " euro";
	
	return 0;
}

