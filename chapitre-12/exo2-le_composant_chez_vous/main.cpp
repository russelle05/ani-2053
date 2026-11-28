#include <iostream>
#include <string>
using namespace std;

int main() {
    string m1, m2, chemin;
    long long I, t = 0, E = 0, d;
    if (!(cin >> m1 >> I >> m2 >> chemin)) return 0;

    string secours = (chemin == "-") ? "planche-sans-nom.nkref.auto" : chemin + ".auto";
    bool change = false, ok = true;
    int sav = 0, err = 0;

    for (string cmd; cin >> cmd;) {
        if (cmd == "TOUCH") change = true;
        else if (cmd == "DISQUE") { string s; cin >> s; ok = (s == "OK"); }
        else if (cmd == "TICK") {
            cin >> d;
            if (d > 0) {
                 t += d; E += d; 
                }
            if (change && E >= I)
             {
                if (ok) { cout << t << " SECOURS\n"; sav++; change = false; E = 0; }
                else    { cout << t << " ECHEC\n"; err++; }
            }
        } 
        else if (cmd == "CTRL_S") {
            if (ok) { cout << t << " MANUELLE\n"; change = false; E = 0; }
            else    { cout << t << " MANUELLE_ECHEC\n"; err++; }
        }
    }

    cout << "SAUVEGARDES " << sav << "\nECHECS " << err
         << "\nEN_ATTENTE " << (change ? "OUI" : "NON")
         << "\nSECOURS_NOM " << secours << "\n";
}