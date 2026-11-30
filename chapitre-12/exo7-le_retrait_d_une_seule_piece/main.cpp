#include <iostream>
#include <string>

using namespace std;

int main() {
    string ligne, nom, sur, court;
    bool ok = false, ex = false, bloc = false;
    int l = 0, c = 0, t = 0, min_r = 0, min_l = 0;

    auto fin = [&]() {
        if (!ok) return;
        int r = c + t;
        cout << nom << " LIGNES " << l << " CONTACTS " << c << " TOUCHEES " << t
             << " RISQUE " << r << " VERDICT " << (t ? "MODIFICATION" : "AJOUT") << "\n";
        if (sur.empty() || r < min_r) { min_r = r; sur = nom; }
        if (court.empty() || l < min_l) { min_l = l; court = nom; }
    };

    while (getline(cin, ligne)) {
        if (!ligne.empty() && ligne.back() == '\r') ligne.pop_back();
        if (ligne.empty()) continue;

        if (ligne.rfind("PATCH ", 0) == 0) {
            fin();
            ok = true;
            nom = ligne.substr(6);
            l = c = t = 0;
            ex = bloc = false;
        } else if (ligne.rfind("FICHIER ", 0) == 0) {
            bloc = false;
            ex = (ligne.rfind("EXISTANT") == ligne.size() - 8 && ligne.size() >= 8);
        } else if (ligne[0] == '+' || ligne[0] == '-') {
            l++;
            if (ligne[0] == '-' && ex) t++;
            if (ex && !bloc) { c++; bloc = true; }
        } else if (ligne[0] == '=') {
            bloc = false;
        }
    }

    fin();
    if (!ok) cout << "AUCUN\n";
    else cout << "LE_PLUS_SUR " << sur << "\nLE_PLUS_COURT " << court << "\n";
}