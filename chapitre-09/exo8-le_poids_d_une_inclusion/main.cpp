#include <iostream>
#include <string>
#include <vector>

using namespace std;

bool est_cpp(const string& nom) {
    return nom.length() >= 4 && nom.substr(nom.length() - 4) == ".cpp";
}
bool est_h(const string& nom) {
    return nom.length() >= 2 && nom.substr(nom.length() - 2) == ".h";
}

int main() {

    int N;
    if (!(cin >> N)) return 0;
    vector<string> noms(N);
    vector<vector<string>> inclus(N);

    for (int i = 0; i < N; ++i) {
        int k;
        cin >> noms[i] >> k;
        inclus[i].resize(k);
        for (int j = 0; j < k; ++j) {
            cin >> inclus[i][j];
        }
    }
    auto inclut_indirectement = [&](auto& self, int index, const string& cible) -> bool {
        for (const string& inc : inclus[index]) {
            if (inc == cible) return true;
            for (int k = 0; k < N; ++k) {
                if (noms[k] == inc) {
                    if (self(self, k, cible)) 
                    return true;
                    break;
                }
            }
        }
        return false;
    };

    auto compter_recompiles = [&](const string& cible) {
        int total = 0;
        if (est_cpp(cible)) {
            total++;
        }
        for (int i = 0; i < N; ++i) {
            if (noms[i] == cible) continue;
            if (inclut_indirectement(inclut_indirectement, i, cible)) {
                if (est_cpp(noms[i])) {
                    total++;
                }
            }
        }
        return total;
    };

    int Q;
    if (!(cin >> Q)) return 0;
    for (int i = 0; i < Q; ++i) {
        string q_nom;
        cin >> q_nom;
        cout << q_nom << " " << compter_recompiles(q_nom) << "\n";
    }
    string plus_lourd = "AUCUN";
    int max_score = -1;
    for (int i = 0; i < N; ++i) {
        if (est_h(noms[i])) {
            int score = compter_recompiles(noms[i]);
            if (score > max_score) {
                max_score = score;
                plus_lourd = noms[i];
            }
        }
    }
    if (max_score == -1) {
        cout << "PLUS_LOURD AUCUN\n";
    } else {
        cout << "PLUS_LOURD " << plus_lourd << " " << max_score << "\n";
    }
    return 0;
}