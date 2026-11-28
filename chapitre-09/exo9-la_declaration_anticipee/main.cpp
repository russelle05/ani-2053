#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main()
 {
    int U;
    if (!(cin >> U))
     return 0;
    vector<string> types;
    vector<bool> besoin_inclusion;

    for (int i = 0; i < U; ++i) {
        string le_type, emploi;
        cin >> le_type >> emploi;

        bool exige_def = (emploi == "VALEUR" || emploi == "BASE" || emploi == "CORPS" || emploi == "TAILLE");
        int index = -1;
        for (size_t j = 0; j < types.size(); ++j) 
        {
            if (types[j] == le_type) {
                index = j;
                break;
            }
        }

        if (index == -1) {
            types.push_back(le_type);
            besoin_inclusion.push_back(exige_def);
        } else {
            if (exige_def) {
                besoin_inclusion[index] = true;
            }
        }
    }
    int A;
    cin >> A;
    vector<string> inclusions_actuelles(A);
    for (int i = 0; i < A; ++i) {
        cin >> inclusions_actuelles[i];
    }
    int nb_inclure = 0;
    int nb_anticiper = 0;
    int nb_retirees = 0;

    for (size_t i = 0; i < types.size(); ++i) {
        if (besoin_inclusion[i]) {
            cout << types[i] << " INCLURE\n";
            nb_inclure++;
        } else {
            cout << types[i] << " ANTICIPER\n";
            nb_anticiper++;
            for (const string& inc : inclusions_actuelles) {
                if (inc == types[i]) {
                    nb_retirees++;
                    break;
                }
            }
        }
    }
    cout << "INCLURE " << nb_inclure << "\n";
    cout << "ANTICIPER " << nb_anticiper << "\n";
    cout << "INCLUSIONS_RETIREES " << nb_retirees << "\n";

    return 0;
}