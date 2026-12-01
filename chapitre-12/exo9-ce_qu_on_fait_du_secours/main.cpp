#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

int main() {
    string nom, mot, instant_doc, instant_secours, etat_verrou;
    int total_proposes = 0;
    int total_effaces = 0;
    int total_lecture_seule = 0;

    while (cin >> nom >> mot >> instant_doc >> mot >> instant_secours >> mot >> etat_verrou) {
        if (etat_verrou == "PRIS") {
            cout << nom << " LECTURE_SEULE\n";
            total_lecture_seule++;
        } else if (instant_secours == "-") {
            if (instant_doc != "-") {
                cout << nom << " OUVRIR_DOCUMENT\n";
            } else {
                cout << nom << " PLANCHE_VIDE\n";
            }
        } else if (instant_doc == "-") {
            cout << nom << " PROPOSER SANS_NOM\n";
            total_proposes++;
        } else if (stoll(instant_secours) <= stoll(instant_doc)) {
            cout << nom << " EFFACER_SECOURS\n";
            total_effaces++;
        } else {
            long long avance = stoll(instant_secours) - stoll(instant_doc);
            long long minutes = avance / 60;
            long long secondes = avance % 60;
            cout << nom << " PROPOSER " << minutes << ":"
                 << setfill('0') << setw(2) << secondes << "\n";
            total_proposes++;
        }
    }

    cout << "PROPOSES " << total_proposes << "\n";
    cout << "EFFACES " << total_effaces << "\n";
    cout << "LECTURE_SEULE " << total_lecture_seule << "\n";
}