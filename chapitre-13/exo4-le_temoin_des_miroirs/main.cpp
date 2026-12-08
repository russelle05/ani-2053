#include <iostream>
#include <string>

using namespace std;
int main() {
    string mot, mode;
    cin >> mot >> mode;

    int n;
    cin >> n;
    int echecs = 0,aveugles = 0;

    for (int i = 0; i < n; i++) {
        string nom;
        int x, y, w, h, fx, fy;
        cin >> nom >> x >> y >> w >> h >> fx >> fy;

        int u0_attendu = x,u1_attendu = x + w;
        if (fx == 1) {
            u0_attendu = x + w;
            u1_attendu = x;
        }

        int v0_attendu = y,v1_attendu = y + h;
        if (fy == 1) {
            v0_attendu = y + h;
            v1_attendu = y;
        }

        int u0 = x, v0 = y,u1 = x + w, v1 = y + h;

        if (mode == "AVEC_CORRECTION") {
            u0 = u0_attendu;
            v0 = v0_attendu;
            u1 = u1_attendu;
            v1 = v1_attendu;
        }

        string verdict;
        if (fx == 0 && fy == 0) {
            verdict = "AVEUGLE";
            aveugles++;
        } else if (u0 == u0_attendu && v0 == v0_attendu && u1 == u1_attendu && v1 == v1_attendu) {
            verdict = "OK";
        } else {
            verdict = "ECHEC";
            echecs++;
        }
        cout << nom << " " << u0 << " " << v0 << " " << u1 << " " << v1 << " " << verdict << "\n";
    }
    cout << "ECHECS " << echecs << "\n";
    cout << "AVEUGLES " << aveugles << "\n";
    cout << "DEFAUT_PROUVE " << (echecs > 0 ? "OUI" : "NON") << "\n";
    return 0;
}