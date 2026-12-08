#include <iostream>
#include <string>

using namespace std;

int main() {
    string mot_fenetre, mot_vue, mot_zoom;
    int largeur_fenetre, hauteur_fenetre;
    int centre_vue_x, centre_vue_y, facteur_zoom;
    int nombre_objets;
    cin >> mot_fenetre >> largeur_fenetre >> hauteur_fenetre;
    cin >> mot_vue >> centre_vue_x >> centre_vue_y >> mot_zoom >> facteur_zoom;
    cin >> nombre_objets;

    int compteur_repares = 0;
     int compteur_casses = 0;
    int compteur_intacts = 0;

    for (int i = 0; i < nombre_objets; i++) {
        string nom_objet, genre_objet;
        int coord_x, coord_y;
        cin >> nom_objet >> genre_objet >> coord_x >> coord_y;

        int proj_x = (coord_x - centre_vue_x) * facteur_zoom + largeur_fenetre / 2;
        int proj_y = (coord_y - centre_vue_y) * facteur_zoom + hauteur_fenetre / 2;
        int donne_x = (genre_objet == "MAIN") ? proj_x : coord_x;
        int donne_y = (genre_objet == "MAIN") ? proj_y : coord_y;
        int voulu_x = (genre_objet == "ECRAN") ? coord_x : proj_x;
        int voulu_y = (genre_objet == "ECRAN") ? coord_y : proj_y;
        int avant_x = donne_x;
        int avant_y = donne_y;
        int apres_x = (donne_x - centre_vue_x) * facteur_zoom + largeur_fenetre / 2;
        int apres_y = (donne_y - centre_vue_y) * facteur_zoom + hauteur_fenetre / 2;
        bool juste_avant = (avant_x == voulu_x && avant_y == voulu_y);
        bool juste_apres = (apres_x == voulu_x && apres_y == voulu_y);

        string statut_objet;
        if (juste_avant && juste_apres) {
            statut_objet = "INTACT";
            compteur_intacts++;
        } else if (!juste_avant && juste_apres) {
            statut_objet = "REPARE";
            compteur_repares++; }
        else {
            statut_objet = "CASSE";
            compteur_casses++;   }

        cout << nom_objet << " AVANT " << avant_x << " " << avant_y
             << " APRES " << apres_x << " " << apres_y
             << " " << statut_objet << "\n";
    }
    cout << "REPARES " << compteur_repares << "\n";
    cout << "CASSES " << compteur_casses << "\n";
    cout << "INTACTS " << compteur_intacts << "\n";
    return 0;
}