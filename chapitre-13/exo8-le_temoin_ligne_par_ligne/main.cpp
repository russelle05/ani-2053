#include <iostream>
#include <string>
#include <vector>

struct Ligne {
    int num;
    std::string auteur;
    std::vector<int> deps;
    std::string texte;
};
int main() {
    std::string mot;
    int r, n;
    if (!(std::cin >> mot >> r)) {
    return 0;
    }
    std::vector<int> defaut(r);
    for (int i = 0; i < r; i++)
     {
        std::cin >> defaut[i];
    }
    std::cin >> n;
    std::vector<Ligne> prog(n + 1);
    for (int i = 0; i < n; i++) {
        Ligne l;
        int d;
        std::cin >> l.num >> l.auteur >> d;
        l.deps.resize(d);
        for (int j = 0; j < d; j++) {
            std::cin >> l.deps[j];
        }
        std::getline(std::cin, l.texte);
        if (!l.texte.empty() && l.texte[0] == ' ') {
            l.texte.erase(0, 1);
        }
        prog[l.num] = l;
    }

    std::vector<bool> gardee(n + 1, true);
    std::vector<bool> decisive(n + 1, false);
    int essais = 0, refus = 0;
    for (int k = n; k >= 1; k--) {
        essais++;
        gardee[k] = false;

        bool casse = false;
        for (int i = 1; i <= n && !casse; i++) {
            if (gardee[i]) {
                for (int dep : prog[i].deps) {
                    if (!gardee[dep]) {
                        casse = true;
                        break;
                    }
                }
            }  }

        if (casse) {
            gardee[k] = true;
            refus++;
            continue; }

        bool manque = false;
        for (int id : defaut)
         {
            if (!gardee[id]) {
                manque = true;
                break;
            }
        }

        if (manque) {
            gardee[k] = true;
            decisive[k] = true;
        }
    }
    int nb_gardees = 0;
    for (int i = 1; i <= n; i++) {
        if (gardee[i]) {
            std::cout << prog[i].num << " " << prog[i].texte << "\n";
            nb_gardees++;
        }
    }
    std::cout << "LIGNES " << nb_gardees << "\n";
    std::cout << "ESSAIS " << essais << "\n";
    std::cout << "REFUS " << refus << "\n";
    std::cout << "DECISIVES";

    bool vide = true;
    int app_min = -1;
    for (int i = 1; i <= n; i++) {
        if (decisive[i]) {
            std::cout << " " << i;
            vide = false;
            if (prog[i].auteur == "APP" && app_min == -1) {
                app_min = i;
            }
        }
    }
    if (vide) {
        std::cout << " AUCUNE";
    }
    std::cout << "\n";

    if (app_min != -1) {
        std::cout << "VERDICT REGARDEZ_LIGNE " << app_min << "\n";
    } else {
        std::cout << "VERDICT TEMOIN_A_ENVOYER\n";
    }
    return 0;
}