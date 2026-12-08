#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    string mot;
    int c1, c2, c3, c4;
    cin >> mot >> c1 >> c2 >> c3 >> c4;

    int n;
    cin >> n;

    int nb_chez_vous = 0,nb_en_dessous = 0,total_minutes = 0;
    vector<string> plus_dune_heure;

    for (int i = 0; i < n; i++) {
        string nom, k1, arrive, k2, lu, k3, ailleurs, k4, temoin;
        cin >> nom >> k1 >> arrive >> k2 >> lu >> k3 >> ailleurs >> k4 >> temoin;

        string etage;
        int q = 1, m = c1;

        if (arrive == "NON") {
            etage = "CHEZ_VOUS";
        } else {
            q = 2;
            m += c2;
            if (lu == "NON") {
                etage = "EN_DESSOUS";
            } else {
                q = 3;
                m += c3;
                if (ailleurs == "ECHOUE") {
                    etage = "EN_DESSOUS";
                } else {
                    q = 4;
                    m += c4;
                    if (temoin == "REPRODUIT") {
                        etage = "EN_DESSOUS";
                    } else {
                        etage = "CHEZ_VOUS";
                    }
                }
            }
        }

        if (etage == "CHEZ_VOUS") {
            nb_chez_vous++;
        } else {
            nb_en_dessous++;
        }

        total_minutes += m;
        if (m > 60) {
            plus_dune_heure.push_back(nom);
        }

        cout << nom << " " << etage << " " << q << " " << m << "\n";
    }

    cout << "CHEZ_VOUS " << nb_chez_vous << "\n";
    cout << "EN_DESSOUS " << nb_en_dessous << "\n";
    cout << "MINUTES " << total_minutes << "\n";
    cout << "PLUS_D_UNE_HEURE";

    if (plus_dune_heure.empty()) {
        cout << " AUCUN\n";
    } else {
        for (const string& nom : plus_dune_heure) {
            cout << " " << nom;
        }
        cout << "\n";
    }
    return 0;
}