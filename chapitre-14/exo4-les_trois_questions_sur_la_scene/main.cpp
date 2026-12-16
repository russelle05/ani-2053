#include <iostream>
#include <set>
#include <string>
#include <vector>
using namespace std;

int main() {
    vector<string> membres;
    set<string> membres_vus;
    vector<string> methodes_publiques;
    set<string> methodes_publiques_vues;
    set<string> appelants;
    set<string> apps;
    bool moteur = false;
    long long corps_total = 0;
    string ligne;
    
    while (getline(cin, ligne)) {
        if (!ligne.empty() && ligne.back() == '\r') ligne.pop_back();
        if (ligne.empty()) continue;

        size_t e1 = ligne.find(' ');
        string genre = ligne.substr(0, e1);
        string reste = (e1 == string::npos) ? "" : ligne.substr(e1 + 1);

        if (genre == "MEMBRE") {
            if (membres_vus.insert(reste).second) {
                membres.push_back(reste);
            }
        } else if (genre == "METHODE") {
            size_t e2 = reste.find(' ');
            string nom = reste.substr(0, e2);
            string acces = reste.substr(e2 + 1);
            if (acces == "PUBLIQUE" && methodes_publiques_vues.insert(nom).second) {
                methodes_publiques.push_back(nom);
            }
        } else if (genre == "CORPS") {
            size_t e2 = reste.find(' ');
            long long nb = stoll(reste.substr(e2 + 1));
            corps_total += nb;
        } else if (genre == "APPEL") {
            appelants.insert(reste);
            if (reste.find("Engine/") == 0 || reste.find("Kernel/") == 0) {
                moteur = true;
            } else if (reste.find("Applications/") == 0) {
                size_t debut = 13; // longueur de "Applications/"
                size_t fin = reste.find('/', debut);
                if (fin != string::npos) {
                    apps.insert(reste.substr(debut, fin - debut));
                } }
        }
    }

    cout << "POSSEDE " << membres.size();
    for (const string& m : membres) cout << " " << m;
    cout << "\n";
    cout << "APPELE_PAR ";
    if (appelants.empty()) cout << "PERSONNE\n";
    else if (moteur) cout << "MOTEUR\n";
    else if (apps.size() == 1) cout << "UNE_APPLICATION " << *apps.begin() << "\n";
    else cout << "APPLICATIONS " << apps.size() << "\n";

    cout << "APPELANTS " << appelants.size() << "\n";
    cout << "PROMET " << methodes_publiques.size();
    
    for (const string& p : methodes_publiques) cout << " " << p;
    cout << "\n";
    cout << "CORPS_EVITES " << corps_total << "\n";
    cout << "VERDICT " << (membres.size() <= 3 ? "SIMPLE" : "RICHE") << "\n";

    return 0;
}