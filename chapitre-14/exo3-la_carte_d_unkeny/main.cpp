#include <iostream>
#include <map>
#include <string>
using namespace std;

int main() {
    map<string, int> nb_fichiers_par_dossier;
    int nb_fichiers_racine = 0;
    int nb_fichiers_total = 0;
    string chemin_fichier;

    while (getline(cin, chemin_fichier)) {
        if (chemin_fichier.empty()) continue;
        nb_fichiers_total++;
        size_t index_slash = chemin_fichier.find('/');

        if (index_slash == string::npos) {
            nb_fichiers_racine++;
        } else {
            string nom_dossier = chemin_fichier.substr(0, index_slash);
            nb_fichiers_par_dossier[nom_dossier]++;
        }
    }

    for (const auto& entree : nb_fichiers_par_dossier) {
        string nom_dossier = entree.first;
        int nb_fichiers = entree.second;
        cout << nom_dossier << " " << nb_fichiers << "\n";
    }
    string dossier_debordant = "AUCUN";
    int nb_dossiers = static_cast<int>(nb_fichiers_par_dossier.size());

    if (nb_dossiers >= 2) {
        string dossier_max = "";
        int max_fichiers = 0;
        bool egalite_au_sommet = false;

        for (const auto& entree : nb_fichiers_par_dossier) {
            string nom_dossier = entree.first;
            int nb_fichiers = entree.second;
            if (nb_fichiers > max_fichiers) {
                max_fichiers = nb_fichiers;
                dossier_max = nom_dossier;
                egalite_au_sommet = false;
            } else if (nb_fichiers == max_fichiers) {
                egalite_au_sommet = true;
            }
        }

        if (!egalite_au_sommet && max_fichiers >= 6) {
            bool est_au_moins_triple = true;
            for (const auto& entree : nb_fichiers_par_dossier) {
                string nom_dossier = entree.first;
                int nb_fichiers = entree.second;

                if (nom_dossier != dossier_max && max_fichiers < 3 * nb_fichiers) {
                    est_au_moins_triple = false;
                }
            }
            if (est_au_moins_triple) {
                dossier_debordant = dossier_max;
            }
        } }

    cout << "RACINE " << nb_fichiers_racine << "\n";
    cout << "DOSSIERS " << nb_dossiers << "\n";
    cout << "FICHIERS " << nb_fichiers_total << "\n";
    cout << "DEBORDE " << dossier_debordant << "\n";

    return 0;
}