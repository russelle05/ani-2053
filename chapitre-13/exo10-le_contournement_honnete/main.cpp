#include <iostream>
#include <string>

using namespace std;

int main() {
    int nombre_defauts;
    if (!(cin >> nombre_defauts)) {
        return 0;
    }

    int total_descendre = 0;
    int total_contourner = 0;
    int total_chercher = 0;
    int total_honnetes = 0;

    for (int i = 0; i < nombre_defauts; i++) {
        string nom, mot_droit, droit, mot_temoin, temoin, mot_genre, genre, mot_correction,mot_livraison,mot_fichiers,mot_commentaire, commentaire,mot_reversible, reversible,mot_retrait, retrait;
        int jours_correction, jours_livraison, nb_fichiers;
        
        cin >> nom
            >> mot_droit >> droit
            >> mot_temoin >> temoin
            >> mot_genre >> genre
            >> mot_correction >> jours_correction
            >> mot_livraison >> jours_livraison
            >> mot_fichiers >> nb_fichiers
            >> mot_commentaire >> commentaire
            >> mot_reversible >> reversible
            >> mot_retrait >> retrait;

            string decision;
        if (droit == "NON") {
            decision = "CONTOURNER";
        } else if (temoin == "NON") {
            decision = "CHERCHER";
        } else if (jours_correction > jours_livraison) {
            decision = "CONTOURNER_ET_TICKET";
        } else {
            decision = "DESCENDRE";
        }

            string qualite = "";
        bool est_contournement = (decision == "CONTOURNER" || decision == "CONTOURNER_ET_TICKET");

          if (est_contournement) {
            if (commentaire == "NON") {
                qualite = "SILENCIEUX";
            } else if (nb_fichiers > 1 || reversible == "NON") {
                qualite = "DEUXIEME_COUCHE";
            } else if (retrait == "NON") {
                qualite = "SANS_RETRAIT";
            } else {
                qualite = "HONNETE";
                total_honnetes++;
            }}

        if (decision == "DESCENDRE") {
            total_descendre++;
        } else if (decision == "CHERCHER") {
            total_chercher++;
        } else {
            total_contourner++; }

     cout << nom << " " << decision;
        if (est_contournement) {
            cout << " " << qualite;
        }
        if (decision != "CHERCHER" && genre == "CONCEPTION") {
            cout << " ANNONCER";
        }
        cout << "\n";
    }
    cout << "DESCENDRE " << total_descendre << "\n";
    cout << "CONTOURNER " << total_contourner << "\n";
    cout << "CHERCHER " << total_chercher << "\n";
    cout << "HONNETES " << total_honnetes << "\n";

    return 0;}