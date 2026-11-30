#include <iostream>
#include <string>

using namespace std;

void step_tick(int s, int I, string mode, string& courant, bool& etoile, bool& change, int& E, int v) {
    if (s >= 1 && ++E >= I && change) {
        string out = courant + ".auto";
        cout << s << " AUTO " << out << " " << v << "\n";
        change = false;
        E = 0;
        if (mode == "NAIF") { courant = out; etoile = false; }
    }
}

int main() {
    string mot, mode, doc, courant, cmd;
    int I, t, s = 0, E = 0, v = 0, a = 0;
    bool etoile = false, change = false;

    cin >> mot >> mode >> mot >> I >> mot >> doc;
    courant = doc;

    while (cin >> t >> cmd) {
        while (s < t - 1) {
            s++;
            step_tick(s, I, mode, courant, etoile, change, E, v);
        }
        if (t > s) s = t;

        if (cmd == "CHANGE") { v++; change = true; etoile = true; }
        else if (cmd == "CTRL_S") {
            cout << s << " MANUEL " << courant << " " << v << "\n";
            if (courant == doc) a = v;
            etoile = false; change = false; E = 0;
        } else if (cmd == "FIN") break;

        step_tick(s, I, mode, courant, etoile, change, E, v);
    }

    cout << "FIN " << t << "\nCHEMIN_COURANT " << courant << "\nETOILE " << (etoile ? "OUI" : "NON")
         << "\nDOCUMENT " << a << " SUR " << v << "\nHORS_DOCUMENT " << (v - a) << "\n";
}