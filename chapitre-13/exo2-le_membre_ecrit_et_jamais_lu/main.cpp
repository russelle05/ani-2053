#include <iostream>
#include <map>
#include <set>
#include <string>
#include <vector>

using namespace std;

int main() {
    string lieu, type, a, b;
    vector<string> ordre;
    set<string> declares, lus, appeles;
    map<string, string> ecrit;
    map<string, vector<string>> getters;
    int ignores = 0;

    while (cin >> lieu >> type) {
        if (type == "COMMENTE") {
            ignores++;
            getline(cin, a);
        } else if (type == "DECL") {
            cin >> a;
            if (!declares.count(a)) {
                declares.insert(a);
                ordre.push_back(a);
            }
        } else if (type == "ECRIT") {
            cin >> a;
            if (!ecrit.count(a)) ecrit[a] = lieu;
        } else if (type == "LU") {
            cin >> a;
            lus.insert(a);
        } else if (type == "GETTER") {
            cin >> a >> b;
            getters[b].push_back(a);
        } else if (type == "APPEL") {
            cin >> a;
            appeles.insert(a);
        }
    }

    int morts = 0;
    for (const string& m : ordre) {
        if (!ecrit.count(m)) {
            cout << m << " JAMAIS_ECRIT\n";
        } else {
            bool vivant = lus.count(m);
            for (const string& g : getters[m]) {
                if (appeles.count(g)) vivant = true;
            }
            if (vivant) {
                cout << m << " VIVANT\n";
            } else {
                cout << m << " MORT " << ecrit[m] << "\n";
                morts++;
            }
        }
    }
    cout << "MORTS " << morts << "\n";
    cout << "IGNORES " << ignores << "\n";
    return 0;
}