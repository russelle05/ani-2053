#include <algorithm>
# include<iostream>
#include<string>
#include<vector>
using namespace std;

int main(){

    int k;
    string nom;
    int e;
    int n;
    if(!(cin>>nom>>k)) return 0;
    vector<string> intouchables(k);
    for (int i=0; i<k; i++)
        cin>>intouchables[i];
    cin>>n;
     int purs = 0; int A_REVOIR =0; int FILETS_A_POSER = 0; 
     vector<string> prets;
     for (int i= 0; i<n ;i++){
        string nom;
        int b;
        cin>>nom>>b;
        bool glue = false, decouper= false;
        for (int j=0; j<b; ++j){
            string besoin;
            cin>>besoin;
            if (besoin == "FENETRE" || besoin == "SOURIS" || besoin == "CLAVIER" || besoin == "GPU") {
                glue = true;
            } else if (besoin == "DISQUE" || besoin == "HORLOGE" || besoin == "RESEAU") {
                decouper = true;
            }
            
        }
        string lieu = glue ? "GLUE" :(decouper ? "DECOUPER" : "FICHIER_PUR");
        int t;
        cin>> t;
        string touche = "INTACT";
        for (int j=0 ; j<t; ++j){
            string partie;
            cin>>partie;
            if(touche =="INTACT" && 
                find(intouchables.begin(), intouchables.end(), partie) != intouchables.end()) {
                touche = "REVOIR " + partie;

        }
     }

     int e=0;
        cin >> e;
        string filet = (e == 0) ? "FILET_D_ABORD" : "FILET_EXISTANT";

        cout << nom << " " << lieu << " " << touche << " " << filet << "\n";

        if (lieu == "FICHIER_PUR") ++purs;
        if (touche != "INTACT") ++A_REVOIR;
        if (filet == "FILET_D_ABORD") ++FILETS_A_POSER;
        if (touche == "INTACT" && filet == "FILET_EXISTANT"){ prets.push_back(nom);}
    }

    cout << "PURS " << purs << "\n";
    cout << "A_REVOIR " << A_REVOIR << "\n";
    cout << "FILETS_A_POSER " << FILETS_A_POSER << "\n";
    cout << "PRETS";
    if (prets.empty()) {
        cout << " AUCUN";
    } else {
        for (const string& p : prets) {cout << " " << p;}
    }
    cout << "\n";

    return 0;
}
