#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

int temps_ecoule = 0, I = 60;
bool change = false;
string f;

bool a(string s) { return f.find(s) != string::npos; }
void reset(int v) { I = v; temps_ecoule = 0; change = false; }
void Touch() { change = true; if (a("DEPUIS_MODIF")) temps_ecoule = 0; }

bool Tick(int d) {
    if (a("ZERO_IGNORE") && d <= 0) return false;
    if (d > 0 || (a("NEGATIF_COMPTE") && d < 0)) temps_ecoule += d;
    return (a("SANS_SALETE") || change) && (a("STRICT") ? temps_ecoule > I : temps_ecoule >= I);
}

void saved() {
    if (!a("SAVED_GARDE_SALETE")) change = false;
    if (!a("SAVED_GARDE_TEMPS")) temps_ecoule = 0;
}

string Secours(string doc) {
    if (a("SECOURS_FIXE")) return "secours.nkref.auto";
    if (a("SECOURS_EST_DOC")) return doc;
    if (doc.empty()) return a("SANS_NOM_VIDE") ? "" : "planche-sans-nom.nkref.auto";
    return doc + ".auto";
}

bool ticks(int k, int d) {
    for (int i = 0; i < k; i++) if (Tick(d)) return true;
    return false;
}

int main() {
    string ligne, nom, mot;
    int det = 0, non_det = 0;
    vector<string> mort;

    while (getline(cin, ligne)) {
        if (ligne.empty()) continue;
        istringstream iss(ligne);
        if (!(iss >> nom >> mot)) continue;
        getline(iss, f);

        vector<int> e;
        reset(60); if (ticks(3600, 1)) e.push_back(1);
        reset(60); Touch(); if (ticks(59, 1)) e.push_back(2); if (!Tick(1)) e.push_back(3);
        reset(60); Touch(); ticks(60, 1); saved(); if (ticks(120, 1)) e.push_back(4); Touch(); if (!Tick(0)) e.push_back(5);
        reset(10); Touch(); saved(); if (ticks(100, 1)) e.push_back(6);

        string doc = "D:/planches/personnages.nkref", s = Secours(doc);
        if (s == doc) e.push_back(7);
        if (s.rfind(doc, 0) != 0) e.push_back(8);
        if (Secours("").empty()) e.push_back(9);

        cout << nom;
        if (e.empty()) cout << " PASSE\n";
        else { cout << " ECHOUE"; for (int x : e) cout << " " << x; cout << "\n"; }

        if (f.find("AUCUN") == string::npos && f.find_first_not_of(" \t") != string::npos) {
            if (e.empty()) { non_det++; mort.push_back(nom); }
            else det++;
        }
    }

    cout << "DETECTES " << det << "\nNON_DETECTES " << non_det << "\nANGLE_MORT";
    if (mort.empty()) cout << " AUCUN";
    for (string n : mort) cout << " " << n;
    cout << "\n";
}
