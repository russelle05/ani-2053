#include <iostream>
#include <map>
#include <set>
#include <string>
#include <vector>
using namespace std;

int main() {
    int n = 0;
    if (!(cin >> n)) return 0;

    vector<string> ordre;
    map<string, set<string>> apps;
    map<string, int> nb_comm;

    for (int i = 0; i < n; i++) {
        string app, lieu, etiq;
        cin >> app >> lieu >> etiq;
        if (!nb_comm.count(etiq)) ordre.push_back(etiq);
        apps[etiq].insert(app);
        nb_comm[etiq]++;
    }
    int m = 0;
    cin >> m;
    map<string, string> lieu_corr;
    map<string, int> casse_corr;

    for (int i = 0; i < m; i++) {
        string etiq, endroit;
        int casse;
        cin >> etiq >> endroit >> casse;
        if (!nb_comm.count(etiq)) continue;
        if (!lieu_corr.count(etiq) || casse < casse_corr[etiq]) {
            lieu_corr[etiq] = endroit;
            casse_corr[etiq] = casse;
        }
    }
    int bib = 0, loc = 0, evites = 0, casse_tot = 0;

    for (const string& etiq : ordre) {
        int k = apps[etiq].size();
        if (k >= 2) {
            bib++;
            evites += nb_comm[etiq];
            if (lieu_corr.count(etiq)) {
                cout << etiq << " BIBLIOTHEQUE " << k
                     << " CORRIGER " << lieu_corr[etiq]
                     << " CASSE " << casse_corr[etiq] << "\n";
                casse_tot += casse_corr[etiq];
            } else {
                cout << etiq << " BIBLIOTHEQUE " << k << " CORRIGER AUCUN\n";
            }
        } else {
            loc++;
            cout << etiq << " LOCAL " << k << "\n";
        }
    }

    cout << "BIBLIOTHEQUE " << bib << "\n";
    cout << "LOCAUX " << loc << "\n";
    cout << "COMMENTAIRES_EVITES " << evites << "\n";
    cout << "CASSE_TOTAL " << casse_tot << "\n";

    return 0;
}