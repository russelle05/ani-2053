#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    int N;
    if (!(cin >> N)) 
    return 0;

    vector<string> types(N), a_list(N), b_list(N);
    bool est_copie = false;
    for (int i = 0; i < N; ++i) {
        cin >> types[i] >> a_list[i];
        if (types[i] == "MOVE" || types[i] == "COPY") {
            cin >> b_list[i];
        }
        if (types[i] == "COPY") {
            est_copie = true;
        }
    }

    if (est_copie) {
        for (int i = 0; i < N; ++i) {
            if (types[i] == "COPY") {
                cout << "REFUSE " << (i + 1) << "\n";
            }
        }
        return 0;
    }

    vector<string> vars;
    vector<int> objet; 
    auto get_var = [&](const string& v) {
        for (size_t i = 0; i < vars.size(); ++i) {
            if (vars[i] == v) return (int)i;
        }
        vars.push_back(v);
        objet.push_back(0);
        return (int)vars.size() - 1;
    };

    int crees = 0, detruits = 0, nuls = 0;
    for (int i = 0; i < N; ++i) {
        string type = types[i];
        string a = a_list[i];
        string b = b_list[i];

        if (type == "NEW") {
            int indice = get_var(a);
            if (objet[indice] != 0) {
                cout << "DETRUIT " << objet[indice] << "\n";
                detruits++;
            }
            crees++;
            objet[indice] = crees;
        } 
        else if (type == "MOVE") {
            int indice_a = get_var(a);
            int indice_b = get_var(b);
            int objet_a = objet[indice_a];
            objet[indice_a] = 0; 
            
            if (objet[indice_b] != 0) {
                cout << "DETRUIT " << objet[indice_b] << "\n";
                detruits++;
            }
            objet[indice_b] = objet_a;
        } 
        else if (type == "RESET") {
            int indice = get_var(a);
            if (objet[indice] != 0) {
                cout << "DETRUIT " << objet[indice] << "\n";
                detruits++;
            }
            objet[indice] = 0;
        } 
        else if (type == "USE") {
            int indice = get_var(a);
            if (objet[indice] == 0) {
                cout << "NUL " << (i + 1) << " " << a << "\n";
                nuls++;
            }
        }
    }
    for (int i = (int)vars.size() - 1; i >= 0; --i) {
        if (objet[i] != 0) {
            cout << "DETRUIT " << objet[i] << "\n";
            detruits++;
        }
    }
    cout << "CREES " << crees << "\n";
    cout << "DETRUITS " << detruits << "\n";
    cout << "NULS " << nuls << "\n";

    return 0;
}